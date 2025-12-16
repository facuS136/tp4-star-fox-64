//
// Created by Lucas N. Ferreira on 08/12/23.
//

#include "HUD.h"
#include "../../Game.h"
#include <string>

#include "Pause.h"

HUD::HUD(class Game* game, const std::string& fontName)
    :UIScreen(game, fontName)
{
    Vector2 healthPos = Vector2(-220.0f, 350.0f);
    mHealth1 = AddImage(
        "../Assets/HUD/ShieldBlue.png",
        healthPos,
        0.75);

    mHealth2 = AddImage(
        "../Assets/HUD/ShieldOrange.png",
        healthPos,
        0.75);

    mHealth3 = AddImage(
        "../Assets/HUD/ShieldRed.png",
        healthPos,
        0.75);

    AddImage(
        "../Assets/HUD/ShieldBar.png",
        healthPos,
        0.75);

    AddText("Score:", Vector2(-300.0f, 300.0f));
    mScore = AddText("0", Vector2(-200.0f, 300.0f));
}

void HUD::SetHealth(int health)
{
    if (health == 3) {
        mHealth1->SetIsVisible(true);
        mHealth2->SetIsVisible(true);
        mHealth3->SetIsVisible(true);
    } else if (health == 2) {
        mHealth1->SetIsVisible(false);
        mHealth2->SetIsVisible(true);
        mHealth3->SetIsVisible(true);
    } else if (health == 1) {
        mHealth1->SetIsVisible(false);
        mHealth2->SetIsVisible(false);
        mHealth3->SetIsVisible(true);
    } else if (health == 0) {
        mHealth1->SetIsVisible(false);
        mHealth2->SetIsVisible(false);
        mHealth3->SetIsVisible(false);
    }
}

void HUD::SetScore(int score)
{
    mScore->SetText(std::to_string(score));
}

void HUD::HandleKeyPress(int key)
{

    switch (key)
    {
        case SDLK_RETURN:
            if (!mGame->IsPaused()) {
                mGame->SetPause(true);
                new Pause(mGame, "../Assets/Fonts/Arial.ttf");
            }
            break;
        default:
            break;
    }
}