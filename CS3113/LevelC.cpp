#include "LevelC.h"

LevelC::LevelC()                                                  : Scene{ {},     nullptr,   nullptr } {}
LevelC::LevelC(Vector2 origin, const char *bgHexCode, int *lives) : Scene{ origin, bgHexCode, lives   } {}

LevelC::~LevelC() { shutdown(); }

// World position of the centre of a map tile.
Vector2 LevelC::tileCentre(int column, int row) const
{
    float left = mOrigin.x - (LEVEL_WIDTH  * TILE_DIMENSION) / 2.0f;
    float top  = mOrigin.y - (LEVEL_HEIGHT * TILE_DIMENSION) / 2.0f;

    return { left + column * TILE_DIMENSION + TILE_DIMENSION / 2.0f,
             top  + row    * TILE_DIMENSION + TILE_DIMENSION / 2.0f };
}

// The map reads straight from mLevelData, so changing these cells opens or
// closes a gate.
void LevelC::setGate(int column, int tile)
{
    for (int row = GATE_FIRST_ROW; row <= GATE_LAST_ROW; row++)
        mLevelData[row * LEVEL_WIDTH + column] = tile;
}

void LevelC::initialise()
{
    mGameState.nextSceneID     = NO_SCENE;
    mGameState.spotlightRadius = NIGHT_SPOTLIGHT;

    mIsDribbling      = true;
    mHasScored        = false;
    mCelebrationTimer = 0.0f;
    mKickCooldown     = 0.0f;

    for (int i = 0; i < FLAG_COUNT; i++)
    {
        mIsGateOpen[i] = false;
        setGate(mGateColumns[i], GATE_TILE);
    }

    /* ----------- AUDIO ----------- */
    mGameState.bgm = LoadMusicStream("assets/music/level3.ogg");
    SetMusicVolume(mGameState.bgm, 0.4f);
    PlayMusicStream(mGameState.bgm);

    mGameState.kickSound   = LoadSound("assets/sounds/kick.wav");
    mGameState.bounceSound = LoadSound("assets/sounds/bounce.wav");
    mGameState.tackleSound = LoadSound("assets/sounds/tackle.wav");
    mGameState.alertSound  = LoadSound("assets/sounds/alert.wav");
    mGameState.targetSound = LoadSound("assets/sounds/target.wav");
    mGameState.gateSound   = LoadSound("assets/sounds/gate.wav");
    mGameState.goalSound   = LoadSound("assets/sounds/goal.wav");
    mGameState.saveSound   = LoadSound("assets/sounds/save.wav");
    SetSoundVolume(mGameState.bounceSound, 0.4f);

    /* ----------- MAP ----------- */
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,   // map grid cols & rows
        (unsigned int *) mLevelData, // grid data
        "assets/map/tiles.png",      // texture filepath
        TILE_DIMENSION,              // tile size
        2, 1,                        // texture cols & rows
        mOrigin                      // in-game origin
    );

    mGrassTexture = LoadTexture("assets/map/grass.png");

    /* ----------- PLAYER ----------- */
    std::map<Direction, std::vector<int>> walkingAtlas = {
        { DOWN,  {  0,  1,  2,  3 } },
        { LEFT,  {  4,  5,  6,  7 } },
        { RIGHT, {  8,  9, 10, 11 } },
        { UP,    { 12, 13, 14, 15 } },
    };

    mGameState.player = new Entity(
        tileCentre(2, 4),               // position
        { 128.0f, 128.0f },             // scale
        "assets/characters/player.png", // texture file address
        ATLAS,                          // single image or atlas?
        { 4, 4 },                       // atlas dimensions
        walkingAtlas,                   // actual atlas
        PLAYER                          // entity type
    );
    mGameState.player->setColliderDimensions({ 38.0f, 50.0f });
    mGameState.player->setSpeed(230);

    /* ----------- BALL ----------- */
    mGameState.ball = new Entity(
        tileCentre(3, 4), { 26.0f, 26.0f }, "assets/ui/ball.png", BALL
    );
    mGameState.ball->setColliderDimensions({ 22.0f, 22.0f });

    /* ----------- DEFENDERS ----------- */
    // 0: patroller guarding the first flag (up and down)
    // 1: chaser sleeping next to the second flag
    // 2: patroller in the slalom room (left and right)
    // 3: chaser sleeping below the third flag
    // 4: goalkeeper (walks up and down the goal line)
    const char *textures[ENEMY_COUNT] = {
        "assets/characters/patroller.png",
        "assets/characters/chaser.png",
        "assets/characters/patroller.png",
        "assets/characters/chaser.png",
        "assets/characters/goalkeeper.png"
    };
    AIType types[ENEMY_COUNT]  = { PATROLLER, CHASER, PATROLLER, CHASER, GOALKEEPER };
    int    speeds[ENEMY_COUNT] = { 100, 115, 100, 115, 80 };

    mEnemySpawns[0] = tileCentre(8, 1);
    mEnemySpawns[1] = tileCentre(20, 7);
    mEnemySpawns[2] = tileCentre(28, 4);
    mEnemySpawns[3] = tileCentre(37, 6);
    mEnemySpawns[4] = tileCentre(47, 4);

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        mEnemies[i] = new Entity(
            mEnemySpawns[i], { 128.0f, 128.0f }, textures[i],
            ATLAS, { 4, 4 }, walkingAtlas, NPC
        );
        mEnemies[i]->setColliderDimensions({ 38.0f, 50.0f });
        mEnemies[i]->setAIType(types[i]);
        mEnemies[i]->setSpeed(speeds[i]);
    }

    /* ----------- FLAGS & GOAL ----------- */
    Vector2 flagPositions[FLAG_COUNT] = {
        tileCentre(10, 1), tileCentre(24, 7), tileCentre(37, 1)
    };

    for (int i = 0; i < FLAG_COUNT; i++)
    {
        mFlags[i]    = new Entity(flagPositions[i], { 48.0f, 40.0f }, "assets/map/flag.png",     TARGET);
        mFlagsHit[i] = new Entity(flagPositions[i], { 48.0f, 40.0f }, "assets/map/flag_hit.png", TARGET);
        mFlagsHit[i]->deactivate();
    }

    mGoal = new Entity(tileCentre(50, 4), { 64.0f, 192.0f }, "assets/map/goal.png", GOAL);
    mGoal->setColliderDimensions({ 32.0f, 176.0f });

    resetPositions();
}

// Puts everyone back where they started, with the ball at the player's feet.
// Gates that were already opened stay open.
void LevelC::resetPositions()
{
    mGameState.player->setPosition(tileCentre(2, 4));
    mGameState.player->resetMovement();
    mGameState.player->setDirection(RIGHT);
    mGameState.player->setFacing({ 1.0f, 0.0f });

    mGameState.ball->setVelocity({ 0.0f, 0.0f });
    mIsDribbling  = true;
    mKickCooldown = 0.0f;

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        mEnemies[i]->setPosition(mEnemySpawns[i]);
        mEnemies[i]->setDirection(DOWN);

        switch (mEnemies[i]->getAIType())
        {
        case CHASER:
            mEnemies[i]->setAIState(IDLE);
            mEnemies[i]->setTint({ 150, 150, 150, 255 }); // asleep
            break;

        case GOALKEEPER:
            mEnemies[i]->setAIState(IDLE);
            mEnemies[i]->setTint(WHITE);
            mEnemies[i]->setDirection(LEFT);
            break;

        case PATROLLER:
        default:
            mEnemies[i]->setAIState(WALKING);
            mEnemies[i]->setTint(WHITE);
            break;
        }
    }

    mEnemies[0]->setPatrolPoints(tileCentre(8, 1),  tileCentre(8, 7));
    mEnemies[2]->setPatrolPoints(tileCentre(28, 4), tileCentre(37, 4));

    // The keeper walks up and down the goal line between these two points.
    mEnemies[KEEPER_INDEX]->setPatrolPoints(tileCentre(47, 3), tileCentre(47, 5));
    mEnemies[KEEPER_INDEX]->setKeeperPacing(true);
}

void LevelC::kick()
{
    if (!mIsDribbling || mHasScored) return;

    mIsDribbling  = false;
    mKickCooldown = KICK_COOLDOWN;

    mGameState.ball->setVelocity(
        Vector2Scale(mGameState.player->getFacing(), KICK_SPEED)
    );
    PlaySound(mGameState.kickSound);
}

void LevelC::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);

    // After a goal, freeze play for a moment before the win screen.
    if (mHasScored)
    {
        mCelebrationTimer -= deltaTime;
        if (mCelebrationTimer <= 0.0f) mGameState.nextSceneID = WIN;
        return;
    }

    Entity *player = mGameState.player;
    Entity *ball   = mGameState.ball;
    Entity *keeper = mEnemies[KEEPER_INDEX];

    player->update(deltaTime, nullptr, mGameState.map);

    /* ----------- BALL ----------- */
    if (mIsDribbling)
    {
        // The ball sits just in front of the player's feet.
        Vector2 feet = Vector2Add(player->getPosition(), { 0.0f, FEET_OFFSET });
        Vector2 ballPosition = Vector2Add(
            feet, Vector2Scale(player->getFacing(), DRIBBLE_DISTANCE)
        );

        float xOverlap, yOverlap;
        if (mGameState.map->isSolidTileAt(ballPosition, &xOverlap, &yOverlap))
            ballPosition = feet;

        ball->setPosition(ballPosition);
    }
    else
    {
        ball->update(deltaTime, nullptr, mGameState.map);

        bool hitWall = ball->isCollidingTop()  || ball->isCollidingBottom() ||
                       ball->isCollidingLeft() || ball->isCollidingRight();
        if (hitWall && GetLength(ball->getVelocity()) > BOUNCE_SOUND_SPEED)
            PlaySound(mGameState.bounceSound);

        if (mKickCooldown > 0.0f) mKickCooldown -= deltaTime;

        // Touching a loose ball picks it back up.
        if (mKickCooldown <= 0.0f && ball->isColliding(player))
        {
            mIsDribbling = true;
            ball->setVelocity({ 0.0f, 0.0f });
        }
    }

    /* ----------- DEFENDERS ----------- */
    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        AIState previousState = mEnemies[i]->getAIState();
        bool    isKeeper      = mEnemies[i]->getAIType() == GOALKEEPER;

        mEnemies[i]->update(deltaTime, isKeeper ? ball : player, mGameState.map);

        if (!isKeeper && previousState != FOLLOWING &&
            mEnemies[i]->getAIState() == FOLLOWING)
            PlaySound(mGameState.alertSound);
    }

    /* ----------- KEEPER SAVES ----------- */
    // The keeper knocks the ball back out, even off the player's feet.
    if (ball->isColliding(keeper) &&
        (mIsDribbling || ball->getVelocity().x >= 0.0f))
    {
        mIsDribbling  = false;
        mKickCooldown = KICK_COOLDOWN;
        ball->setVelocity({ -SAVE_SPEED, 0.0f });
        PlaySound(mGameState.saveSound);
    }

    /* ----------- FLAGS OPEN THE GATES ----------- */
    for (int i = 0; i < FLAG_COUNT; i++)
    {
        if (mIsGateOpen[i] || mIsDribbling || !ball->isColliding(mFlags[i])) continue;

        mIsGateOpen[i] = true;
        setGate(mGateColumns[i], 0);

        mFlags[i]->deactivate();
        mFlagsHit[i]->activate();

        PlaySound(mGameState.targetSound);
        PlaySound(mGameState.gateSound);
    }

    /* ----------- GOAL ----------- */
    if (ball->isColliding(mGoal))
    {
        mHasScored        = true;
        mCelebrationTimer = CELEBRATION_TIME;
        ball->setVelocity({ 0.0f, 0.0f });
        PlaySound(mGameState.goalSound);
        return;
    }

    /* ----------- TACKLES ----------- */
    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        if (!mEnemies[i]->isColliding(player)) continue;

        PlaySound(mGameState.tackleSound);
        (*mLives)--;

        if (*mLives <= 0) mGameState.nextSceneID = LOSE;
        else              resetPositions();

        return;
    }
}

void LevelC::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    // Grass under the whole pitch; the map only draws walls and gates.
    for (int row = 0; row < LEVEL_HEIGHT; row++)
    {
        for (int column = 0; column < LEVEL_WIDTH; column++)
        {
            Vector2 centre = tileCentre(column, row);

            DrawTexturePro(
                mGrassTexture,
                { 0.0f, 0.0f, (float) mGrassTexture.width, (float) mGrassTexture.height },
                { centre.x, centre.y, TILE_DIMENSION, TILE_DIMENSION },
                { TILE_DIMENSION / 2.0f, TILE_DIMENSION / 2.0f },
                0.0f,
                WHITE
            );
        }
    }

    mGameState.map->render();
    mGoal->render();

    for (int i = 0; i < FLAG_COUNT; i++)
    {
        mFlags[i]->render();
        mFlagsHit[i]->render();
    }

    for (int i = 0; i < ENEMY_COUNT; i++) mEnemies[i]->render();

    mGameState.player->render();
    mGameState.ball->render();
}

void LevelC::shutdown()
{
    delete mGameState.player;
    mGameState.player = nullptr;
    delete mGameState.ball;
    mGameState.ball = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;

    for (int i = 0; i < ENEMY_COUNT; i++)
    {
        delete mEnemies[i];
        mEnemies[i] = nullptr;
    }

    for (int i = 0; i < FLAG_COUNT; i++)
    {
        delete mFlags[i];
        mFlags[i] = nullptr;
        delete mFlagsHit[i];
        mFlagsHit[i] = nullptr;
    }

    delete mGoal;
    mGoal = nullptr;

    if (mGrassTexture.id > 0) UnloadTexture(mGrassTexture);
    mGrassTexture = {};

    if (mGameState.bgm.frameCount > 0) UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};

    Sound *sounds[] = {
        &mGameState.kickSound,   &mGameState.bounceSound, &mGameState.tackleSound,
        &mGameState.alertSound,  &mGameState.targetSound, &mGameState.gateSound,
        &mGameState.goalSound,   &mGameState.saveSound
    };
    for (Sound *sound : sounds)
    {
        if (sound->frameCount > 0) UnloadSound(*sound);
        *sound = {};
    }
}
