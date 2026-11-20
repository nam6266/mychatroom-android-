#ifndef MY_CHATROOM_SURVIVORWORLD_H
#define MY_CHATROOM_SURVIVORWORLD_H

#include <cstddef>
#include <random>
#include <vector>
#include "SurvivorEnemy.h"
#include "SurvivorBullet.h"
#include "SurvivorOrb.h"
#include "Explosion.h"

class SurvivorWorld {
public:
    enum class Upgrade : int { None = 0, Laser = 1, Ultimate = 2 };
    enum class UltimateStyle : int { None = 0, Barrage = 1, Beams = 2 };
    static constexpr int kBeamCount = 4;

    SurvivorWorld(std::size_t maxEnemies, std::size_t maxBullets, std::size_t maxBlasts,
                  std::size_t maxOrbs);

    void setScreen(float width, float height);
    void reset();
    void beginTick();
    void setJoystick(float x, float y);
    void update(float dt);
    void chooseUpgrade(Upgrade upgrade);

    bool hasScreen() const { return m_width > 0.0F && m_height > 0.0F; }
    bool isGameOver() const { return m_gameOver; }
    int kills() const { return m_kills; }
    float timeSurvived() const { return m_time; }

    float playerX() const { return m_x; }
    float playerY() const { return m_y; }
    float playerPrevX() const { return m_prevX; }
    float playerPrevY() const { return m_prevY; }
    float playerAngle() const { return m_angle; }
    float playerPrevAngle() const { return m_prevAngle; }
    float playerSize() const { return m_size; }
    float nukeFlash() const { return m_nukeFlash; }

    int level() const { return m_level; }
    int exp() const { return m_exp; }
    int expNeeded() const;
    int laserLevel() const { return m_bullets.level(); }
    bool hasUltimate() const { return m_ultimate; }
    UltimateStyle ultimateStyle() const;
    bool isChoosingUpgrade() const { return m_pendingUpgrades > 0; }
    Upgrade offeredUpgrade() const;

    float beamAngle() const { return m_beamAngle; }
    float prevBeamAngle() const { return m_prevBeamAngle; }
    float beamStart() const;
    float beamLength() const;
    float beamThickness() const;

    const SurvivorEnemies &enemies() const { return m_enemies; }
    const SurvivorBullets &bullets() const { return m_bullets; }
    const Explosions &blasts() const { return m_blasts; }
    const SurvivorOrbs &orbs() const { return m_orbs; }

private:
    void movePlayer(float dt);
    void autoFire(float dt);
    void bulletsHitEnemies();
    void updateBeams(float dt);
    void updateBarrage(float dt);
    void onEnemyKilled(float x, float y, bool byNuke = false);
    void detonateNuke();
    bool isOnScreen(float x, float y) const;
    void addExp(int amount);
    int upgradesLeft() const;

    float m_width = 0.0F;
    float m_height = 0.0F;
    float m_size = 0.0F;
    float m_maxSpeed = 0.0F;
    float m_joyX = 0.0F;
    float m_joyY = 0.0F;
    float m_x = 0.0F, m_y = 0.0F, m_prevX = 0.0F, m_prevY = 0.0F;
    float m_angle = 0.0F, m_prevAngle = 0.0F;

    SurvivorEnemies m_enemies;
    SurvivorBullets m_bullets;
    Explosions m_blasts;
    SurvivorOrbs m_orbs;
    std::vector<int> m_beamHits;
    std::vector<float> m_nukeKills;
    float m_nukeFlash = 0.0F;
    std::mt19937 m_rng;
    float m_fireTimer = 0.0F;
    float m_time = 0.0F;
    int m_kills = 0;
    bool m_gameOver = false;

    int m_level = 1;
    int m_exp = 0;
    int m_pendingUpgrades = 0;
    bool m_ultimate = false;
    float m_beamAngle = 0.0F;
    float m_prevBeamAngle = 0.0F;
    float m_beamTimer = 0.0F;
    float m_barrageAngle = 0.0F;
    float m_barrageTimer = 0.0F;
};

#endif
