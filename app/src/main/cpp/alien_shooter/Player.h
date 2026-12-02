#ifndef MY_CHATROOM_PLAYER_H
#define MY_CHATROOM_PLAYER_H

class Player {
public:
    void reset(float screenWidth, float screenHeight);

    void beginTick();

    void moveBy(float dx);

    float x() const { return m_x; }
    float prevX() const { return m_prevX; }
    float y() const { return m_y; }
    float size() const { return m_size; }
    float hitRadius() const;
    float hitTop() const;
    float hitBottom() const;

private:
    void clampToScreen();

    float m_x = 0.0F;
    float m_prevX = 0.0F;
    float m_y = 0.0F;
    float m_size = 0.0F;
    float m_screenWidth = 0.0F;
};

#endif
