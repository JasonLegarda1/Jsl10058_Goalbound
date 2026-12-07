/**
* Author: Jason Legarda
* Assignment: Goalbound
* Date due: December 7, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Menu.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/Lose.h"
#include "CS3113/Win.h"
#include "CS3113/ShaderProgram.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f,
                FADE_SPEED     = 1.2f;

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

int gLives         = STARTING_LIVES,
    gPreviousLives = STARTING_LIVES;

Scene                     *gCurrentScene = nullptr;
std::map<SceneID, Scene *> gLevels       = {};

Effects *gEffects = nullptr;

Camera2D      gCamera        = {};
ShaderProgram gShader;
Vector2       gLightPosition = { 0.0f, 0.0f };
Texture2D     gLifeTexture   = {};

// Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void renderLives();
void shutdown();

// Keeps the camera from showing the empty space past the ends of the map.
Vector2 getCameraTarget()
{
    GameState state  = gCurrentScene->getState();
    Vector2   target = { state.player->getPosition().x, ORIGIN.y };

    float leftLimit  = state.map->getLeftBoundary()  + ORIGIN.x;
    float rightLimit = state.map->getRightBoundary() - ORIGIN.x;

    if (target.x < leftLimit)  target.x = leftLimit;
    if (target.x > rightLimit) target.x = rightLimit;

    return target;
}

void switchToScene(Scene *scene)
{
    if (gCurrentScene) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();

    gPreviousLives = gLives;

    if (gCurrentScene->getState().player != nullptr)
    {
        gCamera.target = getCameraTarget();
        gEffects->start(FADEIN);
    }
    else gCamera.target = ORIGIN;
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Goalbound");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");
    gLifeTexture = LoadTexture("assets/ui/heart.png");

    gLevels[MENU]    = new Menu(ORIGIN,   "#0B3D21", &gLives);
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#1B2633", &gLives);
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#1B2633", &gLives);
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#0E141C", &gLives);
    gLevels[LOSE]    = new Lose(ORIGIN,   "#0B3D21", &gLives);
    gLevels[WIN]     = new Win(ORIGIN,    "#0B3D21", &gLives);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    gEffects = new Effects(ORIGIN, (float) SCREEN_WIDTH * 1.5f, (float) SCREEN_HEIGHT * 1.5f);
    gEffects->setEffectSpeed(FADE_SPEED);

    switchToScene(gLevels[MENU]);

    gPreviousTicks = (float) GetTime();
    SetTargetFPS(FPS);
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose())
    {
        gAppStatus = TERMINATED;
        return;
    }

    // Number keys jump straight to a level.
    if (IsKeyPressed(KEY_ONE))   { switchToScene(gLevels[LEVEL_A]); return; }
    if (IsKeyPressed(KEY_TWO))   { switchToScene(gLevels[LEVEL_B]); return; }
    if (IsKeyPressed(KEY_THREE)) { switchToScene(gLevels[LEVEL_C]); return; }

    Entity *player = gCurrentScene->getState().player;

    // Menu, Lose and Win screens only listen for Enter.
    if (player == nullptr)
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            if (gCurrentScene == gLevels[MENU]) switchToScene(gLevels[LEVEL_A]);
            else                                switchToScene(gLevels[MENU]);
        }
        return;
    }

    player->resetMovement();

    if      (IsKeyDown(KEY_W)) player->moveUp();
    else if (IsKeyDown(KEY_S)) player->moveDown();

    if      (IsKeyDown(KEY_A)) player->moveLeft();
    else if (IsKeyDown(KEY_D)) player->moveRight();

    if (GetLength(player->getMovement()) > 1.0f) player->normaliseMovement();

    if (IsKeyPressed(KEY_SPACE)) gCurrentScene->kick();
}

void update()
{
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        GameState state = gCurrentScene->getState();
        if (state.nextSceneID != NO_SCENE) break;
        if (state.player == nullptr) continue;

        // A lost life resets the level, so fade back in from black.
        if (gLives < gPreviousLives) gEffects->start(FADEIN);
        gPreviousLives = gLives;

        Vector2 cameraTarget = getCameraTarget();
        panCamera(&gCamera, &cameraTarget);
        gEffects->update(FIXED_TIMESTEP, &gCamera.target);

        gLightPosition = state.ball->getPosition();
    }

    gTimeAccumulator = deltaTime;
}

void renderLives()
{
    for (int i = 0; i < gLives; i++)
    {
        DrawTexturePro(
            gLifeTexture,
            { 0.0f, 0.0f, (float) gLifeTexture.width, (float) gLifeTexture.height },
            { 34.0f + i * 44.0f, 34.0f, 40.0f, 40.0f },
            { 20.0f, 20.0f },
            0.0f,
            WHITE
        );
    }
}

void render()
{
    BeginDrawing();
    BeginMode2D(gCamera);

    if (gCurrentScene->getState().player != nullptr)
    {
        gShader.begin();
        gShader.setVector2("lightPosition", gLightPosition);
        gShader.setFloat("spotlightRadius", gCurrentScene->getState().spotlightRadius);
        gCurrentScene->render();
        gShader.end();

        gEffects->render();
    }
    else gCurrentScene->render();

    EndMode2D();

    if (gCurrentScene->getState().player != nullptr) renderLives();

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;
    gLevels.clear();
    gCurrentScene = nullptr;

    delete gEffects;
    gEffects = nullptr;

    gShader.unload();
    UnloadTexture(gLifeTexture);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        if (gAppStatus != RUNNING) break;

        update();

        if (gCurrentScene->getState().nextSceneID != NO_SCENE)
        {
            SceneID id = gCurrentScene->getState().nextSceneID;
            switchToScene(gLevels[id]);
        }

        render();
    }

    shutdown();

    return 0;
}
