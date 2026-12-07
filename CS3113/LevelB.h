#ifndef LEVELB_H
#define LEVELB_H

#include "Scene.h"

// 1 = stadium wall, 2 = gate. Each flag opens one gate, and a goalkeeper
// guards the net.
class LevelB : public Scene
{
public:
    static constexpr int LEVEL_WIDTH  = 40,
                         LEVEL_HEIGHT =  9;

private:
    unsigned int mLevelData[LEVEL_WIDTH * LEVEL_HEIGHT] = {
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
        1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
        1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
        1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
        1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
    };

    static constexpr int GATE_TILE      = 2,
                         GATE_FIRST_ROW = 3,
                         GATE_LAST_ROW  = 5,
                         FLAG_COUNT     = 2,
                         ENEMY_COUNT    = 4,
                         KEEPER_INDEX   = 3;

    int mGateColumns[FLAG_COUNT] = { 12, 26 }; // flag i opens gate i

    Texture2D mGrassTexture = {};

    Entity *mEnemies[ENEMY_COUNT] = { nullptr, nullptr, nullptr, nullptr };
    Vector2 mEnemySpawns[ENEMY_COUNT];

    Entity *mGoal                 = nullptr;
    Entity *mFlags[FLAG_COUNT]    = { nullptr, nullptr }; // green, waiting
    Entity *mFlagsHit[FLAG_COUNT] = { nullptr, nullptr }; // checkered, done

    bool  mIsGateOpen[FLAG_COUNT] = { false, false };
    bool  mIsDribbling            = false;
    bool  mHasScored              = false;
    float mCelebrationTimer       = 0.0f;
    float mKickCooldown           = 0.0f;

    Vector2 tileCentre(int column, int row) const;
    void    setGate(int column, int tile);
    void    resetPositions();

public:
    static constexpr float TILE_DIMENSION     = 64.0f,
                           KICK_SPEED         = 680.0f,
                           KICK_COOLDOWN      = 0.35f, // before the ball can stick again
                           DRIBBLE_DISTANCE   = 28.0f,
                           FEET_OFFSET        = 20.0f,
                           BOUNCE_SOUND_SPEED = 120.0f,
                           SAVE_SPEED         = 320.0f, // ball speed after a keeper save
                           CELEBRATION_TIME   = 1.6f;

    LevelB();
    LevelB(Vector2 origin, const char *bgHexCode, int *lives);
    ~LevelB();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
    void kick() override;
};

#endif // LEVELB_H
