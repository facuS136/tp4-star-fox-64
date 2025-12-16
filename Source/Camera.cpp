//
// Created by Lucas N. Ferreira on 03/11/25.
//

#include "Camera.h"
#include "Game.h"
#include "Actors/Actor.h"

Camera::Camera(class Game* game, const Vector3 &eye, const Vector3 &target, const Vector3 &up,
        float foy, float near, float far)
      :mGame(game)
      ,mEye(eye)
      ,mTarget(target)
      ,mUp(up)
      ,mFovY(foy)
      ,mNear(near)
      ,mFar(far)
      ,mHDistance(300.0f)
      ,mVDistance(0.0f)
      ,mTDistance(20.0f)
{
    mPerspProjMatrix = Matrix4::CreatePerspectiveFOV(mFovY, Game::WINDOW_WIDTH, Game::WINDOW_HEIGHT, mNear, mFar);
    mViewMatrix = Matrix4::CreateLookAt(mEye, mTarget, mUp);

    mGame->GetRenderer()->SetViewMatrix(mViewMatrix);
    mGame->GetRenderer()->SetProjectionMatrix(mPerspProjMatrix);
}

void Camera::Update(float deltaTime, Actor *targetActor)
{
    if (!targetActor) return;

    Vector3 pos = targetActor->GetPosition();

    mEye = Vector3(pos.x - mHDistance, 0.0f, 0.0f);

    mTarget = pos + (targetActor->GetForward() * mTDistance);

    mViewMatrix = Matrix4::CreateLookAt(mEye, mTarget, mUp);

    // Set matrices in renderer
    mGame->GetRenderer()->SetViewMatrix(mViewMatrix);
    mGame->GetRenderer()->SetProjectionMatrix(mPerspProjMatrix);

    Vector3 p = GetPosition();
    p.z = 0;
    SetPosition(p);
}