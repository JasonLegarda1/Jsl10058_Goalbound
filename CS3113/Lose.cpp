#include "Lose.h"

Lose::Lose(Vector2 origin, const char *bgHexCode, int *lives)
    : Scene{ origin, bgHexCode, lives }
{}

Lose::~Lose() { shutdown(); }

void Lose::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mScreen = LoadTexture("assets/ui/lose.png");
    mSound  = LoadSound("assets/sounds/lose.wav");
    PlaySound(mSound);
}

void Lose::update(float deltaTime) { (void) deltaTime; }

void Lose::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    DrawTexturePro(
        mScreen,
        { 0.0f, 0.0f, (float) mScreen.width, (float) mScreen.height },
        { mOrigin.x, mOrigin.y, mOrigin.x * 2.0f, mOrigin.y * 2.0f },
        mOrigin,
        0.0f,
        WHITE
    );
}

void Lose::shutdown()
{
    if (mScreen.id > 0) UnloadTexture(mScreen);
    mScreen = {};

    if (mSound.frameCount > 0) UnloadSound(mSound);
    mSound = {};
}
