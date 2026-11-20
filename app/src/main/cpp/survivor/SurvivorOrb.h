#ifndef MY_CHATROOM_SURVIVORORB_H
#define MY_CHATROOM_SURVIVORORB_H

#include <cstddef>
#include <vector>

enum class OrbKind : int { Exp = 0, Nuke = 1 };

struct SurvivorOrbState {
    OrbKind kind = OrbKind::Exp;
    float x = 0.0F;
    float y = 0.0F;
    float prevX = 0.0F;
    float prevY = 0.0F;
    float age = 0.0F;
    bool active = false;
};

class SurvivorOrbs {
public:
    struct Collected {
        int exp = 0;
        int nukes = 0;
    };

    explicit SurvivorOrbs(std::size_t maxCount);

    void reset(float screenWidth);
    void beginTick();
    void spawn(float x, float y, OrbKind kind = OrbKind::Exp);
    Collected update(float dt, float playerX, float playerY);
    bool hasNukeOnGround() const;

    const std::vector<SurvivorOrbState> &orbs() const { return m_orbs; }
    float size() const { return m_size; }

private:
    std::vector<SurvivorOrbState> m_orbs;
    float m_size = 0.0F;
    float m_magnetRange = 0.0F;
    float m_flySpeed = 0.0F;
    float m_collectRange = 0.0F;
};

#endif
