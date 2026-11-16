#ifndef MY_CHATROOM_GAMELOOP_H
#define MY_CHATROOM_GAMELOOP_H

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <thread>
#include <vector>
#include "GameWorld.h"

class GameLoop {
public:
    enum State : int { Running = 0, Paused = 1, GameOver = 2 };

    static constexpr int kHeaderSize = 21;

    GameLoop(int ticksPerSecond, std::size_t maxEnemies, std::size_t maxBullets,
             std::size_t maxPowerUps, std::size_t maxExplosions, std::size_t maxAliens,
             std::size_t maxAlienBlasts);
    ~GameLoop();

    GameLoop(const GameLoop &) = delete;
    GameLoop &operator=(const GameLoop &) = delete;

    void start();
    void stop();
    void setPaused(bool paused);

    void setScreen(float width, float height);
    void movePlayerBy(float dx);
    void restart();

    int copySnapshotTo(float *out, int capacity) const;

private:
    using Clock = std::chrono::steady_clock;

    struct PendingInput {
        float dx = 0.0F;
        float width = 0.0F;
        float height = 0.0F;
        bool hasScreen = false;
        bool restart = false;
    };

    struct Snapshot {
        int state = Running;
        int score = 0;
        float playerX = 0.0F, playerPrevX = 0.0F, playerY = 0.0F, playerSize = 0.0F;
        float enemySize = 0.0F;
        std::vector<float> enemies;
        float bulletSize = 0.0F;
        std::vector<float> bullets;
        float powerUpSize = 0.0F;
        std::vector<float> powerUps;
        int weaponLevel = 1;
        float explosionSize = 0.0F;
        std::vector<float> explosions;
        float explosionDuration = 1.0F;
        float alienSize = 0.0F;
        std::vector<float> aliens;
        float alienBlastSize = 0.0F;
        std::vector<float> alienBlasts;
        float alienBlastDuration = 1.0F;
        float laserTimeLeft = 0.0F;
        float laserTopY = 0.0F;
        float laserWidth = 0.0F;
        Clock::time_point tickTime{};
    };

    void run();
    void tick(float dt);
    void publish();

    const int m_ticksPerSecond;
    const Clock::duration m_tickDuration;
    GameWorld m_world;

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
