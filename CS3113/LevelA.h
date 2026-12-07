#ifndef LEVELA_H
#define LEVELA_H

#include "Scene.h"

constexpr int LEVEL_WIDTH  = 32,
              LEVEL_HEIGHT =  9;

// 1 = stadium wall, 2 = gate (opens when the ball hits the flag)
class LevelA : public Scene
{
private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    };

    static constexpr int GATE_TILE      = 2,
                         GATE_COLUMN    = 20,
                         GATE_FIRST_ROW = 3,
                         GATE_LAST_ROW  = 5,
                         ENEMY_COUNT    = 3;

    Texture2D mGrassTexture = {};

    Entity *mEnemies[ENEMY_COUNT] = { nullptr, nullptr, nullptr };
    Vector2 mEnemySpawns[ENEMY_COUNT];

    Entity *mGoal    = nullptr;
    Entity *mFlag    = nullptr; // green flag, waiting to be hit
    Entity *mFlagHit = nullptr; // checkered flag, shown after the hit

    bool  mIsDribbling      = false;
    bool  mIsGateOpen       = false;
    bool  mHasScored        = false;
    float mCelebrationTimer = 0.0f;
    float mKickCooldown     = 0.0f;

    Vector2 tileCentre(int column, int row) const;
    void    setGate(int tile);
    void    resetPositions();

public:
    static constexpr float TILE_DIMENSION     = 64.0f,
                           KICK_SPEED         = 680.0f,
                           KICK_COOLDOWN      = 0.35f, // before the ball can stick again
                           DRIBBLE_DISTANCE   = 28.0f,
                           FEET_OFFSET        = 20.0f,
                           BOUNCE_SOUND_SPEED = 120.0f,
                           CELEBRATION_TIME   = 1.6f;

    LevelA();
    LevelA(Vector2 origin, const char *bgHexCode, int *lives);
    ~LevelA();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void kick() override;
};

#endif // LEVELA_H
