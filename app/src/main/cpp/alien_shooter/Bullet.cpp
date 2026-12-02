#include "Bullet.h"

namespace {
    constexpr float kSizeOfScreenWidth = 0.022F;
    constexpr float kLengthOfSize = 3.0F;
    constexpr float kHitRadiusOfSize = 0.9F;
    constexpr float kSpeedOfHeight = 1.5F;
    constexpr float kFireIntervalSec = 0.15F;
    constexpr float kLaneSpacingOfSize = 2.4F;
}

Bullets::Bullets(std::size_t maxCount) : m_bullets(maxCount) {}

void Bullets::reset(float screenWidth, float screenHeight) {
    m_size = screenWidth * kSizeOfScreenWidth;
    m_speed = screenHeight * kSpeedOfHeight;
    m_fireTimer = kFireIntervalSec;
    for (auto &bullet : m_bullets) {
        bullet = BulletState{};
    }
}

void Bullets::beginTick() {
    for (auto &bullet : m_bullets) {
        bullet.prevX = bullet.x;
        bullet.prevY = bullet.y;
    }
}

void Bullets::update(float dt, float gunX, float gunY, int lanes) {
    const float halfLength = m_size * kLengthOfSize * 0.5F;
    for (auto &bullet : m_bullets) {
        if (!bullet.active) {
            continue;
        }
        bullet.y -= m_speed * dt;
        if (bullet.y + halfLength < 0.0F) {
            bullet.active = false;
        }
    }

    m_fireTimer += dt;
    if (m_fireTimer >= kFireIntervalSec) {
        const float spacing = m_size * kLaneSpacingOfSize;
        const float firstOffset = -0.5F * static_cast<float>(lanes - 1) * spacing;
        int fired = 0;
        for (int lane = 0; lane < lanes; ++lane) {
            BulletState *slot = findInactive();
            if (slot == nullptr) {
                break;
            }
            const float x = gunX + firstOffset + static_cast<float>(lane) * spacing;
            slot->x = x;
            slot->y = gunY;
            slot->prevX = x;
            slot->prevY = gunY;
            slot->active = true;
            ++fired;
        }
        m_fireTimer = fired > 0 ? 0.0F : kFireIntervalSec;
    }
}

float Bullets::hitRadius() const {
    return m_size * kHitRadiusOfSize;
}

BulletState *Bullets::findInactive() {
    for (auto &bullet : m_bullets) {
        if (!bullet.active) {
            return &bullet;
        }
    }
    return nullptr;
}
