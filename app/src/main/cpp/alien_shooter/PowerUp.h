#ifndef MY_CHATROOM_POWERUP_H
#define MY_CHATROOM_POWERUP_H

#include <cstddef>
#include <vector>

enum class PowerUpKind : int { GunUpgrade = 0, Laser = 1 };

struct PowerUpState {
    float x = 0.0F;
    float y = 0.0F;
    float prevX = 0.0F;
    float prevY = 0.0F;
    PowerUpKind kind = PowerUpKind::GunUpgrade;
    bool active = false;
};

class PowerUps {
public:
    explicit PowerUps(std::size_t maxCount);

    void reset(float screenWidth, float screenHeight);
    void beginTick();

    void spawn(float x, float y, PowerUpKind kind);

    void update(float dt);

    void collect(float x, float yTop, float yBottom, float radius,
                 int &gunUpgrades, int &lasers);

    int activeCount(PowerUpKind kind) const;
    const std::vector<PowerUpState> &powerUps() const { return m_powerUps; }
    float size() const { return m_size; }

private:
    std::vector<PowerUpState> m_powerUps;
    float m_screenHeight = 0.0F;
    float m_size = 0.0F;
    float m_speed = 0.0F;
};

#endif
