#ifndef MY_CHATROOM_SURVIVORENEMY_H
#define MY_CHATROOM_SURVIVORENEMY_H

#include <cstddef>
#include <random>
#include <vector>
#include "SurvivorGrid.h"

struct SurvivorEnemyState {
    float x = 0.0F, y = 0.0F;
    float prevX = 0.0F, prevY = 0.0F;
    float age = 0.0F;
    float hitFlash = 0.0F;
    float hp = 0.0F;
    bool active = false;
};

class SurvivorEnemies {
public:
    explicit SurvivorEnemies(std::size_t maxCount);

    void reset(float screenWidth, float screenHeight);
    void beginTick();

    void update(float dt, float targetX, float targetY, float elapsed, std::mt19937 &rng);

    int nearest(float x, float y, float maxDistance) const;
    int touching(float x, float y, float radius) const;
    void touchingSegment(float x0, float y0, float x1, float y1, float halfWidth,
                         std::vector<int> &out) const;
    void destroyInRect(float minX, float minY, float maxX, float maxY, std::vector<float> &outXY);
    bool damage(int index, float amount, float *hitX, float *hitY);

    const std::vector<SurvivorEnemyState> &enemies() const { return m_enemies; }
    float size() const { return m_size; }
    float hitRadius() const;

private:
    void spawn(SurvivorEnemyState &e, float targetX, float targetY, std::mt19937 &rng) const;
    void separate();
    void rebuildGrid(float centerX, float centerY);
    float spawnDistance() const;

    SurvivorGrid m_grid;

    std::vector<SurvivorEnemyState> m_enemies;
    float m_screenWidth = 0.0F, m_screenHeight = 0.0F;
    float m_size = 0.0F;
    float m_speed = 0.0F;
    float m_spawnTimer = 0.0F;
};

#endif
