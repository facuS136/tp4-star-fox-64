//
// Created by Lucas N. Ferreira on 03/11/25.
//

#include "BlockObstacle.h"
#include "../Game.h"

BlockObstacle::BlockObstacle(class Game* game, const bool isExploding)
        :Block(game)
        ,mIsExploding(isExploding)
{
        mColliderComponent = new AABBColliderComponent(
                this,
                1.0,
                1.0,
                1.0,
                Vector3::Zero,
                ColliderLayer::Block,
                true);
        mGame->AddObstacle(this);
}

BlockObstacle::~BlockObstacle()
{
        mGame->RemoveObstacle(this);
}

void BlockObstacle::Explode()
{
        SetState(ActorState::Destroy);

        if (mIsExploding) {
                for (BlockObstacle* obs : mGame->GetObstacles()) {
                        if (
                                Vector3::Distance(obs->GetPosition(), GetPosition()) <= 50.0f
                                && obs != this
                                && obs->GetState() != ActorState::Destroy) {
                                        obs->Explode();
                        }
                }
        }
}