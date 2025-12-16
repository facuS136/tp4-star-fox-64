//
// Created by Lucas N. Ferreira on 02/11/25.
//

#include "Ship.h"
#include "../Actors/BlockObstacle.h"
#include "../Game.h"
#include "../Components/Drawing/MeshComponent.h"
#include "../Components/Physics/AABBColliderComponent.h"
#include "../Components/Physics/RigidBodyComponent.h"
#include "../UI/Screens/HUD.h"
#include "../UI/Screens/GameOver.h"

Ship::Ship(class Game* game)
        : Actor(game)
        , mMeshComponent(nullptr)
        , mCollisionComponent(nullptr)
        , mRigidBody(nullptr)
        , mLaserCooldown(0.f)
        , mInvinsibleCooldown(0.f)
        , mHealth(3)
        , mIsInvincible(false)
        , mTurnDirection(0.0f)
        ,mTurnAcceleration(0.0f)
        ,mTurnVelocity(0.0f)
        ,mSpeed(400.0f)
{
    // MeshComponent
    mMeshComponent = new MeshComponent(this);
    Mesh* mesh = mGame->GetRenderer()->GetMesh("../Assets/Arwing.gpmesh");
    mMeshComponent->SetMesh(mesh);

    // AABBColliderComponent
    mCollisionComponent = new AABBColliderComponent(
        this,
        15.0f,
        40.0f,
        25.0f,
        Vector3::Zero,
        ColliderLayer::Player);

    // RigidBodyComponent
    mRigidBody = new RigidBodyComponent(
        this,
        1.0,
        2.0,
        false);
    SetSpeed(mSpeed);

    // ParticleSystemComponent
    mLaserWeapon = new ParticleSystemComponent<Bullet>(
        this,
        50);

    SetScale(Vector3(2.0f, 2.0f, 2.0f));

    mSound = mGame->GetAudio()->PlaySound("ShipLoop.ogg", true);
    mAlertSound = mGame->GetAudio()->PlaySound("DamageAlert.ogg", true);
    mGame->GetAudio()->PauseSound(mAlertSound);
}

Ship::~Ship()
{
}

void Ship::DealDamage(const int damage)
{
    if (!mIsInvincible) {
        mGame->GetAudio()->PlaySound("ShipHit.wav");
        mGame->GetAudio()->PlaySound("BlockExplode.wav");
        mHealth -= damage;
        mInvinsibleCooldown = 2.0;
        mIsInvincible = true;
    }

    if (mHealth <= 0) {
        mGame->GetAudio()->StopSound(mSound);
        mGame->GetAudio()->StopSound(mAlertSound);
        mGame->GetAudio()->PlaySound("ShipDie.wav");
        mRigidBody->SetVelocity(Vector3::Zero);
        SetState(ActorState::Paused);
        new GameOver(mGame, "../Assets/Fonts/Arial.ttf");
    } else if (mHealth == 1) {
        mGame->GetAudio()->ResumeSound(mAlertSound);
    } else if (mHealth > 1) {
        mGame->GetAudio()->PauseSound(mAlertSound);
    }
}

void Ship::SetSpeed(const float speed)
{
    mSpeed = speed;
    mRigidBody->SetVelocity(Vector3(mSpeed, 0.0f, 0.0f));
}

void Ship::OnUpdate(float deltaTime)
{
    Actor::OnUpdate(deltaTime);

    Vector3 pos = GetPosition();

    if (pos.y < -180.0f)
    {
        pos.y = -180.0f;
    }
    else if (pos.y > 180.0f)
    {
        pos.y = 180.0f;
    }

    if (pos.z < -225.0f)
    {
        pos.z = -225.0f;
    }
    else if (pos.z > 225.0f)
    {
        pos.z = 225.0f;
    }

    SetPosition(pos);

    if (mIsInvincible) {
        mInvinsibleCooldown -= deltaTime;

        if (mInvinsibleCooldown <= 0) {
            mIsInvincible = false;
        }
    }

    if (mLaserCooldown > 0.0f) {
        mLaserCooldown -= deltaTime;
    }

    bool gotHit = false;
    for (BlockObstacle * obs : mGame->GetObstacles()) {
        if (mCollisionComponent->Intersect(obs->GetCollider())) {
            obs->Explode();
            gotHit = true;
        }
    }

    if (gotHit) {
        DealDamage(1);
    }

    Vector3 vel = mRigidBody->GetVelocity();

    float normY = 0.0f;
    float normZ = 0.0f;
    if (mSpeed != 0.0f) {
        normY = vel.y / mSpeed;
        normZ = vel.z / mSpeed;
    }

    float targetRoll = -Math::Clamp(normY, -1.0f, 1.0f) * MAX_ROLL;
    float targetPitch = -Math::Clamp(normZ, -1.0f, 1.0f) * MAX_PITCH;

    float tRoll = Math::Min(1.0f, deltaTime * ROLL_SPEED);
    float tPitch = Math::Min(1.0f, deltaTime * PITCH_SPEED);

    mRotation.x += (targetRoll - mRotation.x) * tRoll;
    mRotation.y += (targetPitch - mRotation.y) * tPitch;
}

void Ship::OnProcessInput(const Uint8 *keyState)
{
    if (keyState[SDL_SCANCODE_W])
    {
        //mGame->GetAudio()->PlaySound("Boost.wav");
        mRigidBody->ApplyForce(Vector3(0.0f, 0.0f, 1000.0f));
    }

    if (keyState[SDL_SCANCODE_S])
    {
        //mGame->GetAudio()->PlaySound("Boost.wav");
        mRigidBody->ApplyForce(Vector3(0.0f, 0.0f, -1000.0f));
    }

    if (keyState[SDL_SCANCODE_A])
    {
        //mGame->GetAudio()->PlaySound("Boost.wav");
        mRigidBody->ApplyForce(Vector3(0.0f, -1000.0f, 0.0f));
    }

    if (keyState[SDL_SCANCODE_D])
    {
        //mGame->GetAudio()->PlaySound("Boost.wav");
        mRigidBody->ApplyForce(Vector3(0.0f, 1000.0f, 0.0f));
    }

    if (keyState[SDL_SCANCODE_SPACE]) {
        if (mLaserCooldown <= 0.0f) {
            mGame->GetAudio()->PlaySound("Shoot.wav");
            mLaserWeapon->EmitParticle(
                1.0,
                mSpeed*2,
                GetForward() * 10.0f);
            mLaserCooldown = 0.25f;
        }
    }
}