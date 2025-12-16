//
// Created by Lucas N. Ferreira on 06/11/25.
//

#include "Block.h"
#include "../Game.h"
#include "../Actors/Ship.h"

Block::Block(class Game* game)
        :Actor(game)
{
        mMeshComponent = new MeshComponent(this);
        Mesh* mesh = mGame->GetRenderer()->GetMesh("../Assets/Cube.gpmesh");
        mMeshComponent->SetMesh(mesh);
}

Block::~Block()
{
}

void Block::OnUpdate(float deltaTime)
{
        if (GetPosition().x < mGame->GetPlayer()->GetPosition().x- 1000) {
                SetState(ActorState::Destroy);
        }
}