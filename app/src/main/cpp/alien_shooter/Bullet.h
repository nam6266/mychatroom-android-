#ifndef MY_CHATROOM_BULLET_H
#define MY_CHATROOM_BULLET_H

#include <cstddef>
#include <vector>

struct BulletState {
    float x = 0.0F;
    float y = 0.0F;
    float prevX = 0.0F;
    float prevY = 0.0F;
    bool active = false;
};

class Bullets {
public:
    explicit Bullets(std::size_t maxCount);

    void reset(float screenWidth, float screenHeight);
    void beginTick();

    void update(float dt, float gunX, float gunY, int lanes);

    std::vector<BulletState> &bullets() { return m_bullets; }
    const std::vector<BulletState> &bullets() const { return m_bullets; }
    float size() const { return m_size; }
    float hitRadius() const;

private:
    BulletState *findInactive();

    std::vector<BulletState> m_bullets;
    float m_size = 0.0F;
    float m_speed = 0.0F;
    float m_fireTimer = 0.0F;
};

#endif
