//
// Created by Lucas N. Ferreira on 04/11/25.
//

#include "Bullet.h"
#include "../../Actors/Actor.h"
#include "../../Game.h"
#include "../Drawing/MeshComponent.h"
#include "../Physics/AABBColliderComponent.h"
#include "../Physics/RigidBodyComponent.h"
#include "../../Actors/BlockObstacle.h"


Bullet::Bullet(class Game* game)
        :Particle(game)
{
    mMeshComponent = new MeshComponent(this);
    Mesh* mesh = mGame->GetRenderer()->GetMesh("../Assets/Laser.gpmesh");
    mMeshComponent->SetMesh(mesh);

    SetScale(Vector3(5.0f, 5.0f, 5.0f));

    mRigidBody = new RigidBodyComponent(this, 1.0, 0.0, false);
    mRigidBody->SetVelocity(Vector3(0.0f, 0.0f, 0.0f));

    mCollisionComponent = new AABBColliderComponent(this, 10.0, 10.0, 10.0, Vector3(2.0f, 2.0f, 2.0f), ColliderLayer::Bullet);
}

Bullet::~Bullet()
{
}

void Bullet::Kill()
{
    Particle::Kill();

    mMeshComponent->SetVisible(false);
    mCollisionComponent->SetEnabled(false);
    mRigidBody->SetVelocity(Vector3::Zero);
}

void Bullet::Awake(const Vector3 &position, const Vector3 &rotation, float lifetime)
{
    Particle::Awake(position, rotation, lifetime);

    mCollisionComponent->SetEnabled(true);
    mMeshComponent->SetVisible(true);
}

void Bullet::Emit(const Vector3 &direction, float speed)
{
    mRigidBody->SetVelocity(direction * speed);
}

void Bullet::OnUpdate(float deltaTime)
{
    for (BlockObstacle * obs : mGame->GetObstacles()) {
        if (mCollisionComponent->Intersect(obs->GetCollider())) {
            mGame->GetAudio()->PlaySound("BlockExplode.wav");
            if (obs->IsExploding()) {
                obs->Explode();
            }
            Kill();
            break;
        }
    }
}