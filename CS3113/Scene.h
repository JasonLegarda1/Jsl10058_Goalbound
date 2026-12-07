#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

struct GameState
{
    Entity *player = nullptr;
    Entity *ball   = nullptr;
    Map    *map    = nullptr;

    Music bgm         = {};
    Sound kickSound   = {};
    Sound bounceSound = {};
    Sound tackleSound = {};
    Sound alertSound  = {};
    Sound targetSound = {};
    Sound gateSound   = {};
    Sound goalSound   = {};
    Sound saveSound   = {};

    float spotlightRadius = 170.0f; // read by main for the shader

    SceneID nextSceneID = NO_SCENE;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";
    int        *mLives           = nullptr;

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode, int *lives);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    // Gameplay scenes override this so main can pass on the Space key.
    virtual void kick() {}

    GameState   getState()           const { return mGameState;       }
    Vector2     getOrigin()          const { return mOrigin;          }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif // SCENE_H
