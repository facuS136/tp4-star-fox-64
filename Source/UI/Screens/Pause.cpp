//
// Created by Lucas N. Ferreira on 06/11/25.
//

#include "Pause.h"
#include "../../Game.h"

Pause::Pause(class Game* game, const std::string& fontName)
        :UIScreen(game, fontName)
{
    AddText("PAUSE", Vector2(0.0f, 0.0f));

    Vector2 contPosition = Vector2(0, -200);
    UIButton *contin = AddButton("Continue",
    [this]() {
                        Close();
                        mGame->SetPause(false);
            },
            contPosition,
            1.0f,
            0.0f,
            40
            );
    contin->SetBackgroundColor(Vector4(Color::Blue, 1));
    contin->SetTextColor(Color::White);

    Vector2 goMenuPosition = Vector2(0, -300);
    UIButton *goMenu = AddButton("Go Menu",
            [this]() {
                    Close();
                    mGame->SetPause(false);
                    mGame->StartFadeTo(true, 0.8f, GameScene::MainMenu);
            },
            goMenuPosition
            );
    goMenu->SetBackgroundColor(Vector4(Color::Blue, 1));
    goMenu->SetTextColor(Color::White);
}

void Pause::HandleKeyPress(int key)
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