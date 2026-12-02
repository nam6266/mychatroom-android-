#include "SurvivorWorld.h"
#include <algorithm>
#include <cmath>

namespace {
    constexpr float kPi = 3.14159265359F;
    constexpr float kShipSizeOfWidth = 0.10F;
    constexpr float kMaxSpeedOfWidth = 0.55F;
    constexpr float kDeadZone = 0.12F;
    constexpr float kTurnSpeed = 10.0F;
    constexpr float kShipHitRadiusOfSize = 0.35F;
    constexpr float kFireIntervalSec = 0.33F;
    constexpr float kBlastSec = 1.2F;
    constexpr float kBlastSizeOfWidth = 0.09F;

    float angleDelta(float from, float to) {
        float d = std::fmod(to - from + kPi, 2.0F * kPi);
        if (d < 0.0F) {
            d += 2.0F * kPi;
        }
        return d - kPi;
    }
}

SurvivorWorld::SurvivorWorld(std::size_t maxEnemies, std::size_t maxBullets, std::size_t maxBlasts)
        : m_enemies(maxEnemies), m_bullets(maxBullets),
          m_blasts(maxBlasts, kBlastSec, kBlastSizeOfWidth),
          m_rng(std::random_device{}()) {}

void SurvivorWorld::setScreen(float width, float height) {
    if (width == m_width && height == m_height) {
        return;
    }
    m_width = width;
    m_height = height;
    m_size = width * kShipSizeOfWidth;
    m_maxSpeed = width * kMaxSpeedOfWidth;
    reset();
}

void SurvivorWorld::reset() {
    m_x = m_y = m_prevX = m_prevY = 0.0F;
    m_angle = m_prevAngle = 0.0F;
    m_joyX = m_joyY = 0.0F;
    m_enemies.reset(m_width, m_height);
    m_bullets.reset(m_width, m_height);
    m_blasts.reset(m_width);
    m_fireTimer = 0.0F;
    m_time = 0.0F;
    m_kills = 0;
    m_gameOver = false;
}

void SurvivorWorld::beginTick() {
    m_prevX = m_x;
    m_prevY = m_y;
    m_prevAngle = m_angle;
    m_enemies.beginTick();
    m_bullets.beginTick();
}

void SurvivorWorld::setJoystick(float x, float y) {
    const float len = std::sqrt(x * x + y * y);
    if (len > 1.0F) {
        x /= len;
        y /= len;
    }
    m_joyX = x;
    m_joyY = y;
}

void SurvivorWorld::update(float dt) {
    if (!hasScreen()) {
        return;
    }
    m_blasts.update(dt);
    if (m_gameOver) {
        return;
    }

    m_time += dt;
    movePlayer(dt);
    m_enemies.update(dt, m_x, m_y, m_time, m_rng);
    m_bullets.update(dt);
    autoFire(dt);
    bulletsHitEnemies();
    if (m_enemies.touching(m_x, m_y, m_size * kShipHitRadiusOfSize) >= 0) {
        m_gameOver = true;
    }
}

void SurvivorWorld::movePlayer(float dt) {
    const float len = std::sqrt(m_joyX * m_joyX + m_joyY * m_joyY);
    if (len < kDeadZone) {
        return;
    }

    const float dirX = m_joyX / len;
    const float dirY = m_joyY / len;
    m_x += dirX * m_maxSpeed  * dt;
    m_y += dirY * m_maxSpeed  * dt;

    const float target = std::atan2(dirX, -dirY);
    const float maxStep = kTurnSpeed * dt;
    m_angle += std::clamp(angleDelta(m_angle, target), -maxStep, maxStep);
    m_angle = angleDelta(0.0F, m_angle);
}

void SurvivorWorld::autoFire(float dt) {
    m_fireTimer += dt;
    if (m_fireTimer < kFireIntervalSec) {
        return;
    }
    const int target = m_enemies.nearest(m_x, m_y, m_bullets.range());
    if (target < 0) {
        m_fireTimer = kFireIntervalSec;
        return;
    }
    const auto &e = m_enemies.enemies()[static_cast<std::size_t>(target)];
    const float dx = e.x - m_x;
    const float dy = e.y - m_y;
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len < 1e-3F) {
        return;
    }
    m_bullets.fire(m_x, m_y, dx / len, dy / len);
    m_fireTimer = 0.0F;
}

void SurvivorWorld::bulletsHitEnemies() {
    for (auto &b : m_bullets.bullets()) {
        if (!b.active) {
            continue;
        }
        const int hit = m_enemies.touching(b.x, b.y, m_bullets.hitRadius());
        if (hit < 0) {
            continue;
        }
        b.active = false;
        float x = 0.0F;
        float y = 0.0F;
        if (m_enemies.damage(hit, &x, &y)) {
            ++m_kills;
            m_blasts.spawn(x, y, m_rng);
        }
    }
}
