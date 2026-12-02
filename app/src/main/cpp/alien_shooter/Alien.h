#ifndef MY_CHATROOM_ALIEN_H
#define MY_CHATROOM_ALIEN_H

#include <cstddef>
#include <random>
#include <vector>

struct AlienState {
    float x = 0.0F;
    float y = 0.0F;
    float prevX = 0.0F;
    float prevY = 0.0F;
    float age = 0.0F;
    float centerX = 0.0F;
    float swayAmp = 0.0F;
    float swayFreq = 0.0F;
    float bobAmp = 0.0F;
    float phase = 0.0F;
    float entryY = 0.0F;
    float fallSpeed = 0.0F;
    int hp = 0;
    float hitFlash = 0.0F;
    bool active = false;
};

enum class AlienHit { None, Damaged, Destroyed };

class Aliens {
public:
    explicit Aliens(std::size_t maxCount);

    void reset(float screenWidth, float screenHeight);
    void beginTick();
    void update(float dt, std::mt19937 &rng);

    AlienHit hitBySegment(float x, float yTop, float yBottom, float radius,
                          float *hitX = nullptr, float *hitY = nullptr);

    int firstInBeam(float x, float halfWidth, float gunY, float *contactY) const;
    AlienHit damage(int index, float *hitX, float *hitY);

    bool collidesWith(float x, float yTop, float yBottom, float radius) const;

    const std::vector<AlienState> &aliens() const { return m_aliens; }
    float size() const { return m_size; }

private:
    bool touches(const AlienState &a, float x, float yTop, float yBottom, float radius) const;
    void spawn(AlienState &a, std::mt19937 &rng) const;
    void place(AlienState &a) const;

    std::vector<AlienState> m_aliens;
    float m_screenWidth = 0.0F;
    float m_screenHeight = 0.0F;
    float m_size = 0.0F;
    float m_spawnTimer = 0.0F;
};

#endif
