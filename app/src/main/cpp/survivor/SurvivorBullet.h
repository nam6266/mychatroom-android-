#ifndef MY_CHATROOM_SURVIVORBULLET_H
#define MY_CHATROOM_SURVIVORBULLET_H

#include <cstddef>
#include <vector>

struct SurvivorBulletState {
    float x = 0.0F, y = 0.0F;
    float prevX = 0.0F, prevY = 0.0F;
    float vx = 0.0F, vy = 0.0F;
    float life = 0.0F;
    bool active = false;
};

class SurvivorBullets {
public:
    static constexpr int kMaxLevel = 6;

    explicit SurvivorBullets(std::size_t maxCount);

    void reset(float screenWidth, float screenHeight);
    void setLevel(int level);
    void beginTick();
    void update(float dt);
    void fire(float x, float y, float dirX, float dirY, float speedScale = 1.0F);

    std::vector<SurvivorBulletState> &bullets() { return m_bullets; }
    const std::vector<SurvivorBulletState> &bullets() const { return m_bullets; }
    int level() const { return m_level; }
    float length() const { return m_length; }
    float thickness() const;
    float hitRadius() const;
    float headOffset() const;
    float range() const { return m_range; }

private:
    std::vector<SurvivorBulletState> m_bullets;
    int m_level = 1;
    float m_length = 0.0F;
    float m_speed = 0.0F;
    float m_range = 0.0F;
};

#endif
