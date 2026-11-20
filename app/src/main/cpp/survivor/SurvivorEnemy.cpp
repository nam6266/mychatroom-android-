#include "SurvivorEnemy.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr float kTwoPi = 6.28318530718F;
    constexpr float kSizeOfScreenWidth = 0.09F;
    constexpr float kHitRadiusOfSize = 0.42F;
    constexpr float kSpeedOfScreenWidth = 0.12F;
    constexpr float kHp = 3.0F;
    constexpr float kHitFlashSec = 0.10F;
    constexpr float kStartSpawnSec = 1.2F;
    constexpr float kFastestSpawnSec = 0.35F;
    constexpr float kRampSec = 90.0F;
    constexpr float kFirstSpawnSec = 1.0F;
    constexpr float kSpacingOfSize = 0.85F;
}

SurvivorEnemies::SurvivorEnemies(std::size_t maxCount) : m_enemies(maxCount) {}

float SurvivorEnemies::hitRadius() const { return m_size * kHitRadiusOfSize; }

float SurvivorEnemies::spawnDistance() const {
    const float halfDiagonal = 0.5F * std::sqrt(m_screenWidth * m_screenWidth +
                                                m_screenHeight * m_screenHeight);
    return halfDiagonal + m_size;
}

void SurvivorEnemies::reset(float screenWidth, float screenHeight) {
    m_screenWidth = screenWidth;
    m_screenHeight = screenHeight;
    m_size = screenWidth * kSizeOfScreenWidth;
    m_speed = screenWidth * kSpeedOfScreenWidth;
    m_spawnTimer = kFirstSpawnSec;
    for (auto &e : m_enemies) {
        e = SurvivorEnemyState{};
    }

    m_grid.configure(m_size, spawnDistance() + m_size, m_enemies.size());
}

void SurvivorEnemies::rebuildGrid(float centerX, float centerY) {
    m_grid.build(static_cast<int>(m_enemies.size()), centerX, centerY,
                 [this](int i, float &x, float &y) {
                     const SurvivorEnemyState &e = m_enemies[static_cast<std::size_t>(i)];
                     x = e.x;
                     y = e.y;
                     return e.active;
                 });
}

void SurvivorEnemies::beginTick() {
    for (auto &e : m_enemies) {
        e.prevX = e.x;
        e.prevY = e.y;
    }
}

void SurvivorEnemies::spawn(SurvivorEnemyState &e, float targetX, float targetY,
                            std::mt19937 &rng) const {
    const float distance = spawnDistance();
    std::uniform_real_distribution<float> angleDist(0.0F, kTwoPi);
    const float angle = angleDist(rng);
    e = SurvivorEnemyState{};
    e.x = targetX + std::cos(angle) * distance;
    e.y = targetY + std::sin(angle) * distance;
    e.prevX = e.x;
    e.prevY = e.y;
    e.hp = kHp;
    e.active = true;
}

void SurvivorEnemies::update(float dt, float targetX, float targetY, float elapsed,
                             std::mt19937 &rng) {
    m_spawnTimer -= dt;
    if (m_spawnTimer <= 0.0F) {
        auto slot = std::find_if(m_enemies.begin(), m_enemies.end(),
                                 [](const SurvivorEnemyState &e) { return !e.active; });
        if (slot != m_enemies.end()) {
            spawn(*slot, targetX, targetY, rng);
        }
        const float ramp = std::min(1.0F, elapsed / kRampSec);
        m_spawnTimer = kStartSpawnSec + (kFastestSpawnSec - kStartSpawnSec) * ramp;
    }

    for (auto &e : m_enemies) {
        if (!e.active) {
            continue;
        }
        e.age += dt;
        e.hitFlash = std::max(0.0F, e.hitFlash - dt);
        const float dx = targetX - e.x;
        const float dy = targetY - e.y;
        const float dist = std::sqrt(dx * dx + dy * dy);
        if (dist > 1e-3F) {
            const float step = std::min(dist, m_speed * dt);
            e.x += dx / dist * step;
            e.y += dy / dist * step;
        }
    }

    rebuildGrid(targetX, targetY);
    separate();

    rebuildGrid(targetX, targetY);
}

void SurvivorEnemies::separate() {
    const float minDist = m_size * kSpacingOfSize;
    const float minDistSq = minDist * minDist;
    const int n = static_cast<int>(m_enemies.size());
    for (int i = 0; i < n; ++i) {
        SurvivorEnemyState &a = m_enemies[static_cast<std::size_t>(i)];
        if (!a.active) {
            continue;
        }
        m_grid.forEachCandidate(a.x, a.y, minDist, [&](int j) {
            if (j <= i) {
                return true;
            }
            SurvivorEnemyState &b = m_enemies[static_cast<std::size_t>(j)];
            if (!b.active) {
                return true;
            }
            float dx = b.x - a.x;
            float dy = b.y - a.y;
            const float distSq = dx * dx + dy * dy;
            if (distSq >= minDistSq) {
                return true;
            }
            float dist = std::sqrt(distSq);
            if (dist < 1e-3F) {
                dx = 1.0F;
                dy = 0.0F;
                dist = 1.0F;
            }
            const float push = (minDist - dist) * 0.5F;
            a.x -= dx / dist * push;  a.y -= dy / dist * push;
            b.x += dx / dist * push;  b.y += dy / dist * push;
            return true;
        });
    }
}

int SurvivorEnemies::nearest(float x, float y, float maxDistance) const {
    int best = -1;
    float bestSq = maxDistance * maxDistance;
    for (int i = 0; i < static_cast<int>(m_enemies.size()); ++i) {
        const auto &e = m_enemies[static_cast<std::size_t>(i)];
        if (!e.active) {
            continue;
        }
        const float dx = e.x - x;
        const float dy = e.y - y;
        const float dSq = dx * dx + dy * dy;
        if (dSq < bestSq) {
            bestSq = dSq;
            best = i;
        }
    }
    return best;
}

int SurvivorEnemies::touching(float x, float y, float radius) const {
    const float reach = radius + hitRadius();
    int found = -1;
    m_grid.forEachCandidate(x, y, reach, [&](int i) {
        const auto &e = m_enemies[static_cast<std::size_t>(i)];
        if (!e.active) {
            return true;
        }
        const float dx = e.x - x;
        const float dy = e.y - y;
        if (dx * dx + dy * dy < reach * reach) {
            found = i;
            return false;
        }
        return true;
    });
    return found;
}

void SurvivorEnemies::touchingSegment(float x0, float y0, float x1, float y1, float halfWidth,
                                      std::vector<int> &out) const {
    out.clear();
    const float dx = x1 - x0;
    const float dy = y1 - y0;
    const float lengthSq = dx * dx + dy * dy;
    const float reach = halfWidth + hitRadius();
    const float step = std::max(1.0F, m_grid.cellSize());
    const float length = std::sqrt(lengthSq);
    const int samples = static_cast<int>(std::ceil(length / step)) + 1;
    const float queryRadius = reach + step * 0.5F;
    for (int s = 0; s < samples; ++s) {
        const float t = (samples > 1) ? static_cast<float>(s) / static_cast<float>(samples - 1) : 0.0F;
        m_grid.forEachCandidate(x0 + dx * t, y0 + dy * t, queryRadius, [&](int i) {
            const auto &e = m_enemies[static_cast<std::size_t>(i)];
            if (!e.active) {
                return true;
            }
            float u = 0.0F;
            if (lengthSq > 0.0F) {
                u = std::clamp(((e.x - x0) * dx + (e.y - y0) * dy) / lengthSq, 0.0F, 1.0F);
            }
            const float cx = x0 + dx * u - e.x;
            const float cy = y0 + dy * u - e.y;
            if (cx * cx + cy * cy < reach * reach) {
                out.push_back(i);
            }
            return true;
        });
    }
    std::sort(out.begin(), out.end());
    out.erase(std::unique(out.begin(), out.end()), out.end());
}

void SurvivorEnemies::destroyInRect(float minX, float minY, float maxX, float maxY,
                                    std::vector<float> &outXY) {
    outXY.clear();
    for (auto &e : m_enemies) {
        if (e.active && e.x >= minX && e.x <= maxX && e.y >= minY && e.y <= maxY) {
            e.active = false;
            outXY.push_back(e.x);
            outXY.push_back(e.y);
        }
    }
}

bool SurvivorEnemies::damage(int index, float amount, float *hitX, float *hitY) {
    SurvivorEnemyState &e = m_enemies[static_cast<std::size_t>(index)];
    e.hp -= amount;
    if (e.hp > 0.0F) {
        e.hitFlash = kHitFlashSec;
        return false;
    }
    e.active = false;
    if (hitX != nullptr) {
        *hitX = e.x;
    }
    if (hitY != nullptr) {
        *hitY = e.y;
    }
    return true;
}
