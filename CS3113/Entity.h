#ifndef ENTITY_H
#define ENTITY_H

#include "Map.h"

enum Direction    { LEFT, UP, RIGHT, DOWN              }; // For walking
enum EntityStatus { ACTIVE, INACTIVE                   };
enum EntityType   { PLAYER, NPC, BALL, TARGET, GOAL    };
enum AIType       { PATROLLER, CHASER, GOALKEEPER      };
enum AIState      { WALKING, IDLE, FOLLOWING           };

class Entity
{
private:
    Vector2 mPosition;
    Vector2 mMovement;
    Vector2 mVelocity;
    Vector2 mFacing;

    Vector2 mScale;
    Vector2 mColliderDimensions;

    Texture2D   mTexture;
    TextureType mTextureType;
    Vector2     mSpriteSheetDimensions;

    std::map<Direction, std::vector<int>> mAnimationAtlas;
    std::vector<int>                      mAnimationIndices;
    Direction                             mDirection;
    int                                   mFrameSpeed;

    int   mCurrentFrameIndex = 0;
    float mAnimationTime     = 0.0f;

    int   mSpeed;
    float mAngle;
    Color mTint = WHITE;

    bool mIsCollidingTop    = false;
    bool mIsCollidingBottom = false;
    bool mIsCollidingRight  = false;
    bool mIsCollidingLeft   = false;

    EntityStatus mEntityStatus = ACTIVE;
    EntityType   mEntityType;

    AIType  mAIType  = PATROLLER;
    AIState mAIState = IDLE;

    Vector2 mPatrolStart = { 0.0f, 0.0f };
    Vector2 mPatrolEnd   = { 0.0f, 0.0f };
    bool    mIsHeadingToEnd = true;
    bool    mIsKeeperPacing = false; // keeper walks post to post instead of tracking the ball

    void checkCollisionY(Map *map);
    void checkCollisionX(Map *map);

    void resetColliderFlags()
    {
        mIsCollidingTop    = false;
        mIsCollidingBottom = false;
        mIsCollidingRight  = false;
        mIsCollidingLeft   = false;
    }

    void animate(float deltaTime);
    void moveTowards(Vector2 point);
    void AIActivate(Entity *target);
    void AIPatrol(Entity *target);
    void AIChase(Entity *target);
    void AIGoalkeep(Entity *ball);

public:
    static constexpr int   DEFAULT_SIZE        = 250;
    static constexpr int   DEFAULT_SPEED       = 200;
    static constexpr int   DEFAULT_FRAME_SPEED = 8;

    static constexpr float PATROL_SPOT_RANGE  = 230.0f, // patroller notices you
                           PATROL_LOSE_RANGE  = 380.0f, // patroller gives up
                           PATROL_ALERT_BOOST = 1.4f,   // speed multiplier when alert
                           CHASE_WAKE_RANGE   = 260.0f, // chaser wakes up
                           KEEPER_SHOT_SPEED  = 200.0f, // ball speed that counts as a shot
                           KEEPER_DIVE_RANGE  = 400.0f, // how far out the keeper reacts
                           KEEPER_DIVE_BOOST  = 2.2f,   // speed multiplier when diving
                           BALL_FRICTION      = 420.0f, // speed lost per second
                           BALL_BOUNCE        = 0.7f;   // speed kept after a wall bounce

    Entity();
    Entity(
        Vector2     position,
        Vector2     scale,
        const char *textureFilepath,
        EntityType  entityType
    );
    Entity(
        Vector2                               position,
        Vector2                               scale,
        const char                           *textureFilepath,
        TextureType                           textureType,
        Vector2                               spriteSheetDimensions,
        std::map<Direction, std::vector<int>> animationAtlas,
        EntityType                            entityType
    );
    ~Entity();

    void update(float deltaTime, Entity *player, Map *map);
    void render();
    void normaliseMovement() { Normalise(&mMovement); }

    void activate()   { mEntityStatus  = ACTIVE;   }
    void deactivate() { mEntityStatus  = INACTIVE; }
    void displayCollider();

    bool isActive() const { return mEntityStatus == ACTIVE; }
    bool isColliding(const Entity *other) const;

    void moveUp()    { mMovement.y = -1; mDirection = UP;    }
    void moveDown()  { mMovement.y =  1; mDirection = DOWN;  }
    void moveLeft()  { mMovement.x = -1; mDirection = LEFT;  }
    void moveRight() { mMovement.x =  1; mDirection = RIGHT; }

    void resetMovement() { mMovement = { 0.0f, 0.0f }; }

    Vector2     getPosition()              const { return mPosition;              }
    Vector2     getMovement()              const { return mMovement;              }
    Vector2     getVelocity()              const { return mVelocity;              }
    Vector2     getFacing()                const { return mFacing;                }
    Vector2     getScale()                 const { return mScale;                 }
    Vector2     getColliderDimensions()    const { return mColliderDimensions;    }
    Vector2     getSpriteSheetDimensions() const { return mSpriteSheetDimensions; }
    Texture2D   getTexture()               const { return mTexture;               }
    TextureType getTextureType()           const { return mTextureType;           }
    Direction   getDirection()             const { return mDirection;             }
    int         getFrameSpeed()            const { return mFrameSpeed;            }
    int         getSpeed()                 const { return mSpeed;                 }
    float       getAngle()                 const { return mAngle;                 }
    EntityType  getEntityType()            const { return mEntityType;            }
    AIType      getAIType()                const { return mAIType;                }
    AIState     getAIState()               const { return mAIState;               }

    bool isCollidingTop()    const { return mIsCollidingTop;    }
    bool isCollidingBottom() const { return mIsCollidingBottom; }
    bool isCollidingLeft()   const { return mIsCollidingLeft;   }
    bool isCollidingRight()  const { return mIsCollidingRight;  }

    std::map<Direction, std::vector<int>> getAnimationAtlas() const { return mAnimationAtlas; }

    void setPosition(Vector2 newPosition)
        { mPosition = newPosition;                 }
    void setMovement(Vector2 newMovement)
        { mMovement = newMovement;                 }
    void setVelocity(Vector2 newVelocity)
        { mVelocity = newVelocity;                 }
    void setFacing(Vector2 newFacing)
        { mFacing = newFacing;                     }
    void setScale(Vector2 newScale)
        { mScale = newScale;                       }
    void setColliderDimensions(Vector2 newDimensions)
        { mColliderDimensions = newDimensions;     }
    void setSpriteSheetDimensions(Vector2 newDimensions)
        { mSpriteSheetDimensions = newDimensions;  }
    void setSpeed(int newSpeed)
        { mSpeed = newSpeed;                       }
    void setFrameSpeed(int newSpeed)
        { mFrameSpeed = newSpeed;                  }
    void setAngle(float newAngle)
        { mAngle = newAngle;                       }
    void setTint(Color newTint)
        { mTint = newTint;                         }
    void setEntityType(EntityType entityType)
        { mEntityType = entityType;                }
    void setDirection(Direction newDirection)
    {
        mDirection = newDirection;

        if (mTextureType == ATLAS) mAnimationIndices = mAnimationAtlas.at(mDirection);
    }
    void setAIState(AIState newState)
        { mAIState = newState;                     }
    void setAIType(AIType newType)
        { mAIType = newType;                       }
    void setKeeperPacing(bool isPacing)
        { mIsKeeperPacing = isPacing;              }
    void setPatrolPoints(Vector2 start, Vector2 end)
    {
        mPatrolStart    = start;
        mPatrolEnd      = end;
        mIsHeadingToEnd = true;
    }
};

#endif // ENTITY_H
