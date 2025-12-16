//
// Created by Lucas N. Ferreira on 06/11/25.
//

#include "MainMenu.h"
#include "../../Game.h"

MainMenu::MainMenu(class Game* game, const std::string& fontName)
        :UIScreen(game, fontName)
{
        Vector2 logoPosition = Vector2(0, 100);
        AddImage("../Assets/Logo.png", logoPosition);

        Vector2 startPosition = Vector2(0, -200);
        UIButton *start = AddButton("Start",
                [this]() {
                        Close();
                        mGame->StartFadeTo(true, 0.8f, GameScene::Level1);
                },
                startPosition,
                1.0f,
                0.0f,
                40
                );
        start->SetBackgroundColor(Vector4(Color::Blue, 1));
        start->SetTextColor(Color::White);


        Vector2 exitPosition = Vector2(0, -300);
        UIButton *exit = AddButton("Exit",
                [this]() {
                        mGame->Quit();
                },
                exitPosition
                );
        exit->SetBackgroundColor(Vector4(Color::Blue, 1));
        exit->SetTextColor(Color::White);
}

void MainMenu::HandleKeyPress(int key)
{
        if (mButtons.empty())
        {
                return;
        }

        switch (key)
        {
        case SDLK_DOWN:
                if (mSelectedButtonIndex >= 0)
                {
                        mButtons[mSelectedButtonIndex]->SetHighlighted(false);
                        mSelectedButtonIndex = (mSelectedButtonIndex + 1) % mButtons.size();
                        mButtons[mSelectedButtonIndex]->SetHighlighted(true);
                }
                else
                {
                        mSelectedButtonIndex = 0;
                        mButtons[mSelectedButtonIndex]->SetHighlighted(true);
                }
                break;
        case SDLK_UP:
                if (mSelectedButtonIndex >= 0)
                {
                        mButtons[mSelectedButtonIndex]->SetHighlighted(false);
                        mSelectedButtonIndex = (mSelectedButtonIndex - 1 + mButtons.size()) % mButtons.size();
                        mButtons[mSelectedButtonIndex]->SetHighlighted(true);
                }
                else
                {
                        mSelectedButtonIndex = 0;
                        mButtons[mSelectedButtonIndex]->SetHighlighted(true);
                }
                break;
        case SDLK_RETURN:
                if (mSelectedButtonIndex >= 0)
                {
                        mButtons[mSelectedButtonIndex]->OnClick();
                }
                break;
        default:
                break;
        }
}