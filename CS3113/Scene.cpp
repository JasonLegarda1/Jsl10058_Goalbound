#include "Scene.h"

Scene::Scene() : mOrigin{ {} } {}

Scene::Scene(Vector2 origin, const char *bgHexCode, int *lives)
    : mOrigin{ origin }, mBGColourHexCode{ bgHexCode }, mLives{ lives }
{}
