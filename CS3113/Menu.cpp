#include "Menu.h"

Menu::Menu(Vector2 origin, const char *bgHexCode, int *lives)
    : Scene{ origin, bgHexCode, lives }
{}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    *mLives = STARTING_LIVES;

    mScreen = LoadTexture("assets/ui/menu.png");
}

void Menu::update(float deltaTime) { (void) deltaTime; }

void Menu::render()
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

void Menu::shutdown()
{
    if (mScreen.id > 0) UnloadTexture(mScreen);
    mScreen = {};
}
