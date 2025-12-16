//
// Created by Lucas N. Ferreira on 06/11/25.
//

#include "GameOver.h"
#include "../../Game.h"

GameOver::GameOver(class Game* game, const std::string& fontName)
        :UIScreen(game, fontName)
{
        AddText("GAME OVER", Vector2(0.0f, 0.0f));

        Vector2 exitPosition = Vector2(0, -300);
        UIButton *exit = AddButton("Press Enter",
                [this]() {
                        Close();
                        mGame->StartFadeTo(true, 0.8f, GameScene::MainMenu);
                },
                exitPosition
                );
        exit->SetBackgroundColor(Vector4(Color::Blue, 1));
        exit->SetTextColor(Color::White);
}

void GameOver::HandleKeyPress(int key)
{
        if (key == SDLK_RETURN) {
                if (mSelectedButtonIndex >= 0)
                {
                        mButtons[mSelectedButtonIndex]->OnClick();
                }
        }
}