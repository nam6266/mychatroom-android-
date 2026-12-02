#ifndef MY_CHATROOM_ENEMY_H
#define MY_CHATROOM_ENEMY_H

#include <cstddef>
#include <random>
#include <vector>

struct EnemyState {
    float x = 0.0F;
    float y = 0.0F;
    float prevX = 0.0F;
    float prevY = 0.0F;
    bool active = false;
};

class Enemy {
public:
    explicit Enemy(std::size_t maxCount);

    void reset(float screenWidth, float screenHeight);
    void beginTick();

    int update(float dt, std::mt19937 &rng);

    int firstInBeam(float x, float halfWidth, float gunY, float *contactY) const;
    void destroy(int index, float *hitX, float *hitY);

    bool collidesWith(float x, float yTop, float yBottom, float radius) const;

    bool hitBySegment(float x, float yTop, float yBottom, float radius,
                      float *hitX = nullptr, float *hitY = nullptr);

    const std::vector<EnemyState> &enemies() const { return m_enemies; }
    float size() const { return m_size; }

private:
    EnemyState *findInactive();
    bool touches(const EnemyState &enemy, float x, float yTop, float yBottom, float radius) const;
    void spawn(EnemyState &enemy, std::mt19937 &rng) const;

    std::vector<EnemyState> m_enemies;
    float m_screenWidth = 0.0F;
    float m_screenHeight = 0.0F;
    float m_size = 0.0F;
    float m_speed = 0.0F;
    float m_spawnTimer = 0.0F;
};

#endif
