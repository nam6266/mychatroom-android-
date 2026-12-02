#ifndef MY_CHATROOM_EXPLOSION_H
#define MY_CHATROOM_EXPLOSION_H

#include <cstddef>
#include <random>
#include <vector>

struct ExplosionState {
    float x = 0.0F;
    float y = 0.0F;
    float age = 0.0F;
    float seed = 0.0F;
    bool active = false;
};

class Explosions {
public:
    Explosions(std::size_t maxCount, float durationSec, float sizeOfScreenWidth);

    void reset(float screenWidth);
    void spawn(float x, float y, std::mt19937 &rng);
    void update(float dt);

    const std::vector<ExplosionState> &explosions() const { return m_explosions; }
    float size() const { return m_size; }
    float duration() const { return m_duration; }

private:
    std::vector<ExplosionState> m_explosions;
    float m_duration;
    float m_sizeOfScreenWidth;
    float m_size = 0.0F;
};

#endif
