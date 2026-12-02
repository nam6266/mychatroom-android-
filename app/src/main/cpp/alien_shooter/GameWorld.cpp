#include "GameWorld.h"
#include <algorithm>

namespace {
    constexpr int kPointsPerDodge = 1;
    constexpr int kPointsPerKill = 10;
    constexpr int kPointsPerAlien = 25;
    constexpr float kUpgradeDropChance = 0.20F;
    constexpr float kLaserDropChance = 0.08F;
    constexpr float kLaserDurationSec = 6.0F;
    constexpr float kLaserHitsPerSec = 20.0F;
    constexpr float kLaserWidthOfScreen = 0.035F;
    constexpr float kMeteorBlastSec = 0.55F, kMeteorBlastSize = 0.22F;
    constexpr float kAlienBlastSec = 1.2F, kAlienBlastSize = 0.16F;
}

GameWorld::GameWorld(std::size_t maxEnemies, std::size_t maxBullets, std::size_t maxPowerUps,
                     std::size_t maxExplosions, std::size_t maxAliens, std::size_t maxAlienBlasts)
        : m_enemy(maxEnemies), m_bullets(maxBullets), m_powerUps(maxPowerUps),
          m_explosions(maxExplosions, kMeteorBlastSec, kMeteorBlastSize),
          m_aliens(maxAliens),
          m_alienBlasts(maxAlienBlasts, kAlienBlastSec, kAlienBlastSize),
          m_rng(std::random_device{}()) {}

void GameWorld::setScreen(float width, float height) {
    if (width == m_width && height == m_height) {
        return;
    }
    m_width = width;
    m_height = height;
    reset();
}

void GameWorld::reset() {
    m_player.reset(m_width, m_height);
    m_enemy.reset(m_width, m_height);
    m_bullets.reset(m_width, m_height);
    m_powerUps.reset(m_width, m_height);
    m_explosions.reset(m_width);
    m_aliens.reset(m_width, m_height);
    m_alienBlasts.reset(m_width);
    m_score = 0;
    m_weaponLevel = 1;
    m_laserTime = 0.0F;
    m_laserTopY = 0.0F;
    m_laserDamageTimer = 0.0F;
    m_gameOver = false;
}

void GameWorld::beginTick() {
    m_player.beginTick();
    m_enemy.beginTick();
    m_bullets.beginTick();
    m_powerUps.beginTick();
    m_aliens.beginTick();
}

void GameWorld::movePlayerBy(float dx) {
    if (m_gameOver || !hasScreen()) {
        return;
    }
    m_player.moveBy(dx);
}

void GameWorld::update(float dt) {
    if (!hasScreen()) {
        return;
    }
    m_explosions.update(dt);
    m_alienBlasts.update(dt);
    if (m_gameOver) {
        return;
    }

    m_score += m_enemy.update(dt, m_rng) * kPointsPerDodge;
    m_aliens.update(dt, m_rng);

    const float gunY = m_player.y() - m_player.size() * 0.5F;
    const bool laserOn = m_laserTime > 0.0F;
    m_bullets.update(dt, m_player.x(), gunY, laserOn ? 0 : m_weaponLevel);

    for (auto &bullet : m_bullets.bullets()) {
        if (!bullet.active) {
            continue;
        }
        float hitX = 0.0F;
        float hitY = 0.0F;
        if (m_enemy.hitBySegment(bullet.x, bullet.y, bullet.prevY, m_bullets.hitRadius(),
                                 &hitX, &hitY)) {
            bullet.active = false;
            onMeteorKilled(hitX, hitY);
        } else {
            const AlienHit hit = m_aliens.hitBySegment(bullet.x, bullet.y, bullet.prevY,
                                                       m_bullets.hitRadius(), &hitX, &hitY);
            if (hit == AlienHit::None) {
                continue;
            }
            bullet.active = false;
            onAlienHit(hit, hitX, hitY);
        }
    }

    if (laserOn) {
        updateLaser(dt, gunY);
    }

    m_powerUps.update(dt);
    int gunUpgrades = 0;
    int lasers = 0;
    m_powerUps.collect(m_player.x(), m_player.hitTop(), m_player.hitBottom(),
                       m_player.hitRadius(), gunUpgrades, lasers);
    m_weaponLevel = std::min(kMaxWeaponLevel, m_weaponLevel + gunUpgrades);
    if (lasers > 0) {
        m_laserTime = kLaserDurationSec;
    }

    if (m_enemy.collidesWith(m_player.x(), m_player.hitTop(), m_player.hitBottom(),
                             m_player.hitRadius()) ||
        m_aliens.collidesWith(m_player.x(), m_player.hitTop(), m_player.hitBottom(),
                              m_player.hitRadius())) {
        m_gameOver = true;
    }
}

void GameWorld::onMeteorKilled(float x, float y) {
    m_score += kPointsPerKill;
    m_explosions.spawn(x, y, m_rng);
    maybeDropUpgrade(x, y);
}

void GameWorld::onAlienHit(AlienHit hit, float x, float y) {
    if (hit != AlienHit::Destroyed) {
        return;
    }
    m_score += kPointsPerAlien;
    m_alienBlasts.spawn(x, y, m_rng);
    maybeDropUpgrade(x, y);
}

float GameWorld::laserWidth() const {
    return m_width * kLaserWidthOfScreen;
}

void GameWorld::updateLaser(float dt, float gunY) {
    m_laserTime = std::max(0.0F, m_laserTime - dt);
    const float x = m_player.x();
    const float halfWidth = laserWidth() * 0.5F;

    float meteorContactY = 0.0F;
    float alienContactY = 0.0F;
    const int meteor = m_enemy.firstInBeam(x, halfWidth, gunY, &meteorContactY);
    const int alien = m_aliens.firstInBeam(x, halfWidth, gunY, &alienContactY);
    const bool targetIsMeteor = meteor >= 0 && (alien < 0 || meteorContactY >= alienContactY);
    const bool targetIsAlien = alien >= 0 && !targetIsMeteor;

    m_laserTopY = targetIsMeteor ? meteorContactY : targetIsAlien ? alienContactY : 0.0F;

    m_laserDamageTimer += dt;
    const float hitInterval = 1.0F / kLaserHitsPerSec;
    if (m_laserDamageTimer < hitInterval) {
        return;
    }
    m_laserDamageTimer -= hitInterval;
    float hitX = 0.0F;
    float hitY = 0.0F;
    if (targetIsMeteor) {
        m_enemy.destroy(meteor, &hitX, &hitY);
        onMeteorKilled(hitX, hitY);
    } else if (targetIsAlien) {
        onAlienHit(m_aliens.damage(alien, &hitX, &hitY), hitX, hitY);
    } else {
    }
}

void GameWorld::maybeDropUpgrade(float x, float y) {
    std::uniform_real_distribution<float> roll(0.0F, 1.0F);
    const float r = roll(m_rng);
    if (r < kLaserDropChance) {
        if (m_powerUps.activeCount(PowerUpKind::Laser) == 0) {
            m_powerUps.spawn(x, y, PowerUpKind::Laser);
        }
        return;
    }
    if (m_weaponLevel + m_powerUps.activeCount(PowerUpKind::GunUpgrade) >= kMaxWeaponLevel) {
        return;
    }
    if (r < kLaserDropChance + kUpgradeDropChance) {
        m_powerUps.spawn(x, y, PowerUpKind::GunUpgrade);
    }
}
