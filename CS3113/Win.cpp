#include "Win.h"

Win::Win(Vector2 origin, const char *bgHexCode, int *lives)
    : Scene{ origin, bgHexCode, lives }
{}

Win::~Win() { shutdown(); }

void Win::initialise()
{
    mGameState.nextSceneID = NO_SCENE;

    mScreen = LoadTexture("assets/ui/win.png");
}

void Win::update(float deltaTime) { (void) deltaTime; }

void Win::render()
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

void Win::shutdown()
{
    if (mScreen.id > 0) UnloadTexture(mScreen);
    mScreen = {};
}
