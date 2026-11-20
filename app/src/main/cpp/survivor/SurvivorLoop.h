#ifndef MY_CHATROOM_SURVIVORLOOP_H
#define MY_CHATROOM_SURVIVORLOOP_H

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>
#include "SurvivorWorld.h"

class SurvivorLoop {
public:
    enum State : int { Running = 0, Paused = 1, GameOver = 2, LevelUp = 3 };

    static constexpr int kHeaderSize = 27;

    SurvivorLoop(int ticksPerSecond, std::size_t maxEnemies, std::size_t maxBullets,
                 std::size_t maxBlasts, std::size_t maxOrbs);
    ~SurvivorLoop();

    SurvivorLoop(const SurvivorLoop &) = delete;
    SurvivorLoop &operator=(const SurvivorLoop &) = delete;

    void start();
    void stop();
    void setPaused(bool paused);

    void setScreen(float width, float height);
    void setJoystick(float x, float y);
    void restart();
    void chooseUpgrade(int upgrade);

    int copySnapshotTo(float *out, int capacity) const;

private:
    using Clock = std::chrono::steady_clock;

    struct PendingInput {
        float width = 0.0F, height = 0.0F;
        bool hasScreen = false;
        float joyX = 0.0F, joyY = 0.0F;
        bool restart = false;
        int upgrade = 0;
    };

    struct Snapshot {
        int state = Running;
        float x = 0.0F, prevX = 0.0F, y = 0.0F, prevY = 0.0F;
        float angle = 0.0F, prevAngle = 0.0F;
        float size = 0.0F;
        float enemySize = 0.0F, bulletSize = 0.0F, blastSize = 0.0F, blastDuration = 1.0F;
        std::vector<float> enemies;
        std::vector<float> bullets;
        std::vector<float> blasts;
        std::vector<float> orbs;
        int kills = 0;
        float time = 0.0F;
        int level = 1;
        int exp = 0;
        int expNeeded = 1;
        int laserLevel = 1;
        int ultimate = 0;
        int offered = 0;
        float bulletLength = 0.0F;
        float beamAngle = 0.0F;
        float prevBeamAngle = 0.0F;
        float beamStart = 0.0F;
        float beamLength = 0.0F;
        float beamThickness = 0.0F;
        float orbSize = 0.0F;
        float nukeFlash = 0.0F;
        Clock::time_point tickTime{};
    };

    void run();
    void tick(float dt);
    void publish();

    const int m_ticksPerSecond;
    const Clock::duration m_tickDuration;
    SurvivorWorld m_world;

    std::thread m_thread;
    std::atomic<bool> m_running{false};
    std::atomic<bool> m_paused{false};
    std::mutex m_wakeMutex;
    std::condition_variable m_wakeCv;

    std::mutex m_inputMutex;
    PendingInput m_pending;

    mutable std::mutex m_snapshotMutex;
    Snapshot m_snapshot;
};

#endif
