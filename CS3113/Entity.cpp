#include "Entity.h"

Entity::Entity()
    : mPosition{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f },
      mVelocity{ 0.0f, 0.0f }, mFacing{ 1.0f, 0.0f },
      mScale{ DEFAULT_SIZE, DEFAULT_SIZE },
      mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
      mTexture{}, mTextureType{ SINGLE }, mSpriteSheetDimensions{},
      mAnimationAtlas{ {} }, mAnimationIndices{}, mDirection{ RIGHT },
      mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED }, mAngle{ 0.0f },
      mEntityType{ NPC }
{}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
)
    : mPosition{ position }, mMovement{ 0.0f, 0.0f },
      mVelocity{ 0.0f, 0.0f }, mFacing{ 1.0f, 0.0f }, mScale{ scale },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mTextureType{ SINGLE }, mSpriteSheetDimensions{}, mAnimationAtlas{ {} },
      mAnimationIndices{}, mDirection{ RIGHT }, mFrameSpeed{ 0 },
      mSpeed{ DEFAULT_SPEED }, mAngle{ 0.0f }, mEntityType{ entityType }
{}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<Direction, std::vector<int>> animationAtlas,
    EntityType                            entityType
)
    : mPosition{ position }, mMovement{ 0.0f, 0.0f },
      mVelocity{ 0.0f, 0.0f }, mFacing{ 1.0f, 0.0f }, mScale{ scale },
      mColliderDimensions{ scale }, mTexture{ LoadTexture(textureFilepath) },
      mTextureType{ textureType },
      mSpriteSheetDimensions{ spriteSheetDimensions },
      mAnimationAtlas{ animationAtlas },
      mAnimationIndices{ animationAtlas.at(RIGHT) }, mDirection{ RIGHT },
      mFrameSpeed{ DEFAULT_FRAME_SPEED }, mSpeed{ DEFAULT_SPEED },
      mAngle{ 0.0f }, mEntityType{ entityType }
{}

Entity::~Entity()
{
    UnloadTexture(mTexture);
}

void Entity::checkCollisionY(Map *map)
{
    if (map == nullptr) return;

    Vector2 topCentreProbe = { mPosition.x,
                               mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 topLeftProbe   = { mPosition.x - (mColliderDimensions.x / 2.0f),
                               mPosition.y - (mColliderDimensions.y / 2.0f) };
    Vector2 topRightProbe  = { mPosition.x + (mColliderDimensions.x / 2.0f),
                               mPosition.y - (mColliderDimensions.y / 2.0f) };

    Vector2 bottomCentreProbe = {
        mPosition.x, mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomLeftProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };
    Vector2 bottomRightProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y + (mColliderDimensions.y / 2.0f) };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ABOVE (moving up the screen)
    if ((map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y < 0.0f)
    {
        mPosition.y     += yOverlap * 1.01f; // push down
        mVelocity.y      = 0.0f;
        mIsCollidingTop  = true;
    }

    // COLLISION BELOW (moving down the screen)
    if ((map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y > 0.0f)
    {
        mPosition.y        -= yOverlap * 1.01f; // push up
        mVelocity.y         = 0.0f;
        mIsCollidingBottom  = true;
    }
}

void Entity::checkCollisionX(Map *map)
{
    if (map == nullptr) return;

    // Top-down movement can touch a wall with the top or bottom of the
    // collider, not just the middle, so we probe three heights per side.
    float probeHeight = (mColliderDimensions.y / 2.0f) * 0.8f;

    Vector2 leftCentreProbe  = { mPosition.x - (mColliderDimensions.x / 2.0f),
                                 mPosition.y };
    Vector2 leftTopProbe     = { leftCentreProbe.x, mPosition.y - probeHeight };
    Vector2 leftBottomProbe  = { leftCentreProbe.x, mPosition.y + probeHeight };

    Vector2 rightCentreProbe = { mPosition.x + (mColliderDimensions.x / 2.0f),
                                 mPosition.y };
    Vector2 rightTopProbe    = { rightCentreProbe.x, mPosition.y - probeHeight };
    Vector2 rightBottomProbe = { rightCentreProbe.x, mPosition.y + probeHeight };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ON RIGHT (moving right)
    if ((map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightBottomProbe, &xOverlap, &yOverlap)) &&
        mVelocity.x > 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x       -= xOverlap * 1.01f; // push left
        mVelocity.x        = 0.0f;
        mIsCollidingRight  = true;
    }

    // COLLISION ON LEFT (moving left)
    if ((map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftBottomProbe, &xOverlap, &yOverlap)) &&
        mVelocity.x < 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x      += xOverlap * 1.01f; // push right
        mVelocity.x       = 0.0f;
        mIsCollidingLeft  = true;
    }
}

bool Entity::isColliding(const Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance =
        fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance =
        fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

void Entity::animate(float deltaTime)
{
    mAnimationIndices = mAnimationAtlas.at(mDirection);

    mAnimationTime        += deltaTime;
    float secondsPerFrame  = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

// Sets mMovement to a unit vector pointing at the point, and faces the
// sprite along whichever axis the movement is strongest on.
void Entity::moveTowards(Vector2 point)
{
    Vector2 difference = Vector2Subtract(point, mPosition);

    if (GetLength(difference) < 2.0f) return;

    mMovement = difference;
    Normalise(&mMovement);

    if (fabs(mMovement.x) > fabs(mMovement.y))
        mDirection = mMovement.x > 0.0f ? RIGHT : LEFT;
    else
        mDirection = mMovement.y > 0.0f ? DOWN : UP;
}

// Walks back and forth between two points. If the player gets close, the
// patroller turns red, speeds up and chases until the player escapes.
void Entity::AIPatrol(Entity *target)
{
    float distance = Vector2Distance(mPosition, target->getPosition());

    switch (mAIState)
    {
    case WALKING:
    {
        Vector2 destination = mIsHeadingToEnd ? mPatrolEnd : mPatrolStart;

        if (Vector2Distance(mPosition, destination) < 4.0f)
            mIsHeadingToEnd = !mIsHeadingToEnd;

        moveTowards(destination);

        if (distance < PATROL_SPOT_RANGE) mAIState = FOLLOWING;
        break;
    }

    case FOLLOWING:
        moveTowards(target->getPosition());

        if (distance > PATROL_LOSE_RANGE) mAIState = WALKING;
        break;

    default:
        mAIState = WALKING;
        break;
    }

    mTint = (mAIState == FOLLOWING) ? Color{ 255, 90, 90, 255 } : WHITE;
}

// Stands still and greyed out until the player comes near, then wakes up
// and chases the player for the rest of the attempt.
void Entity::AIChase(Entity *target)
{
    switch (mAIState)
    {
    case IDLE:
        if (Vector2Distance(mPosition, target->getPosition()) < CHASE_WAKE_RANGE)
            mAIState = FOLLOWING;
        break;

    case FOLLOWING:
        moveTowards(target->getPosition());
        break;

    default:
        mAIState = IDLE;
        break;
    }

    mTint = (mAIState == IDLE) ? Color{ 150, 150, 150, 255 } : WHITE;
}

void Entity::AIGoalkeep(Entity *ball)
{
    Vector2 ballPosition = ball->getPosition();

    bool isShotComing = ball->getVelocity().x > KEEPER_SHOT_SPEED &&
                        ballPosition.x < mPosition.x &&
                        mPosition.x - ballPosition.x < KEEPER_DIVE_RANGE;

    mAIState = isShotComing ? FOLLOWING : IDLE;

    // A keeper with a speed of 0 holds its spot in the middle of the goal.
    if (mSpeed > 0)
    {
        if (mIsKeeperPacing)
        {
            // Walk up and down between the posts, ignoring the ball.
            Vector2 destination = mIsHeadingToEnd ? mPatrolEnd : mPatrolStart;

            if (Vector2Distance(mPosition, destination) < 4.0f)
                mIsHeadingToEnd = !mIsHeadingToEnd;

            moveTowards(destination);
        }
        else
        {
            float targetY = fminf(fmaxf(ballPosition.y, mPatrolStart.y), mPatrolEnd.y);
            moveTowards({ mPatrolStart.x, targetY });
        }
    }

    if (GetLength(mMovement) == 0.0f) mDirection = LEFT; // face the pitch

    mTint = (mAIState == FOLLOWING) ? Color{ 255, 150, 40, 255 } : WHITE;
}

void Entity::AIActivate(Entity *target)
{
    resetMovement();

    switch (mAIType)
    {
    case PATROLLER:
        AIPatrol(target);
        break;

    case CHASER:
        AIChase(target);
        break;

    case GOALKEEPER:
        AIGoalkeep(target);
        break;

    default:
        break;
    }
}

void Entity::update(float deltaTime, Entity *player, Map *map)
{
    if (mEntityStatus == INACTIVE) return;

    if (mEntityType == NPC && player != nullptr) AIActivate(player);

    resetColliderFlags();

    if (mEntityType == BALL)
    {
        // A loose ball keeps its velocity and slows down from friction.
        float speed = GetLength(mVelocity);

        if (speed > 0.0f)
        {
            float newSpeed = fmaxf(0.0f, speed - BALL_FRICTION * deltaTime);
            mVelocity      = Vector2Scale(mVelocity, newSpeed / speed);
        }
    }
    else
    {
        float speed = (float) mSpeed;

        if (mEntityType == NPC && mAIState == FOLLOWING)
        {
            if (mAIType == PATROLLER)  speed *= PATROL_ALERT_BOOST;
            if (mAIType == GOALKEEPER) speed *= KEEPER_DIVE_BOOST;
        }

        mVelocity = Vector2Scale(mMovement, speed);
    }

    Vector2 velocityBeforeCollision = mVelocity;

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(map);

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(map);

    // The ball bounces off walls instead of stopping dead.
    if (mEntityType == BALL)
    {
        if (mIsCollidingTop || mIsCollidingBottom)
            mVelocity.y = -velocityBeforeCollision.y * BALL_BOUNCE;
        if (mIsCollidingLeft || mIsCollidingRight)
            mVelocity.x = -velocityBeforeCollision.x * BALL_BOUNCE;
    }

    bool isMoving = GetLength(mMovement) != 0.0f;

    if (isMoving)
    {
        mFacing = mMovement;
        Normalise(&mFacing);
    }

    if (mTextureType == ATLAS)
    {
        if (isMoving) animate(deltaTime);
        else
        {
            mAnimationIndices = mAnimationAtlas.at(mDirection);
            mCurrentFrameIndex = 0; // standing pose
        }
    }
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    Rectangle textureArea;

    switch (mTextureType)
    {
    case ATLAS:
        textureArea = getUVRectangle(
            &mTexture,
            mAnimationIndices[mCurrentFrameIndex],
            mSpriteSheetDimensions.x,
            mSpriteSheetDimensions.y
        );
        break;

    case SINGLE:
    default:
        textureArea = { // top-left corner
                        0.0f,
                        0.0f,

                        // bottom-right corner (of texture)
                        static_cast<float>(mTexture.width),
                        static_cast<float>(mTexture.height)
        };
        break;
    }

    Rectangle destinationArea = { mPosition.x,
                                  mPosition.y,
                                  static_cast<float>(mScale.x),
                                  static_cast<float>(mScale.y) };

    Vector2 originOffset = { static_cast<float>(mScale.x) / 2.0f,
                             static_cast<float>(mScale.y) / 2.0f };

    DrawTexturePro(
        mTexture, textureArea, destinationArea, originOffset, mAngle, mTint
    );

    // displayCollider();
}

void Entity::displayCollider()
{
    Rectangle colliderBox = { mPosition.x - mColliderDimensions.x / 2.0f,
                              mPosition.y - mColliderDimensions.y / 2.0f,
                              mColliderDimensions.x,
                              mColliderDimensions.y };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}
