// ----------------------------------------------------------------
// From Game Programming in C++ by Sanjay Madhav
// Copyright (C) 2017 Sanjay Madhav. All rights reserved.
// 
// Released under the BSD License
// See LICENSE in root directory for full details.
// ----------------------------------------------------------------

#include <algorithm>
#include <vector>
#include <fstream>
#include "Game.h"
#include "Random.h"
#include "Actors/Actor.h"
#include "Actors/Ship.h"
#include "Actors/BlockObstacle.h"
#include "Camera.h"
#include "UI/Screens/HUD.h"
#include "UI/Screens/MainMenu.h"
#include "UI/Screens/Pause.h"
#include "UI/UIRect.h"

Game::Game()
        :mWindow(nullptr)
        ,mRenderer(nullptr)
        ,mTicksCount(0)
        ,mIsRunning(true)
        ,mIsDebugging(false)
        ,mUpdatingActors(false)
        ,mShip(nullptr)
        ,mCamera(nullptr)
        ,mAudio(nullptr)
        ,mHUD(nullptr)
        ,mNextBlock(0)
        ,mNextObstacle(0)
        ,mIsPaused(false)
        ,mFadeRect(nullptr)
{

}

bool Game::Initialize()
{
    Random::Init();

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
        return false;
    }

    // Init SDL Image
    int imgFlags = IMG_INIT_PNG;
    if (!(IMG_Init(imgFlags) & imgFlags))
    {
        SDL_Log("Unable to initialize SDL_image: %s", IMG_GetError());
        return false;
    }

    // Initialize SDL_ttf
    if (TTF_Init() != 0)
    {
        SDL_Log("Failed to initialize SDL_ttf");
        return false;
    }

    // Initialize SDL_mixer
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) == -1)
    {
        SDL_Log("Failed to initialize SDL_mixer");
        return false;
    }

    mWindow = SDL_CreateWindow("TP4: Star Fox", 40, 40, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);
    if (!mWindow)
    {
        SDL_Log("Failed to create window: %s", SDL_GetError());
        return false;
    }

    mRenderer = new Renderer(mWindow);
    mRenderer->Initialize(WINDOW_WIDTH, WINDOW_HEIGHT);

    mAudio = new AudioSystem();

    mFadeRect = new UIRect(this,
                       Vector2(0.0f, 0.0f),
                       Vector2(static_cast<float>(WINDOW_WIDTH), static_cast<float>(WINDOW_HEIGHT)),
                       1.0f, 0.0f, 10000);

    mFadeRect->SetColor(Vector4(Color::Black, 0.0f));

    SetScene(GameScene::MainMenu);

    mTicksCount = SDL_GetTicks();

    return true;
}

void Game::UnloadScene()
{
    if (mAudio) {
        mAudio->StopAllSounds();
    }

    // Use state so we can call this from withing an a actor update
    for(auto *actor : mActors) {
        actor->SetState(ActorState::Destroy);
    }

    // Delete UI screens
    for (auto ui : mUIStack) {
        delete ui;
    }
    mUIStack.clear();

    // Delete obstacle patterns
    for (auto pattern : mObstaclePatterns) {
        for (auto obstacle : pattern) {
            delete obstacle;
        }
    }
    mObstaclePatterns.clear();
}

void Game::SetScene(GameScene nextScene)
{
    UnloadScene();

    switch (nextScene) {
        case GameScene::MainMenu:
            mGameState = GameScene::MainMenu;
            new MainMenu(this, "../Assets/Fonts/Arial.ttf");
            break;

        case GameScene::Level1:
            mGameState = GameScene::Level1;
            mHUD = new HUD(this, "../Assets/Fonts/Arial.ttf");

            mMusicSound = mAudio->PlaySound("Music.ogg", true);

            mShip = new Ship(this);
            mShip->SetPosition(Vector3(-300.0f, 0.0f, 0.0f));

            Vector3 eye(-300.0f, 0.0f, 0.0f);
            Vector3 target(20.0f, 0.0f, 0.0f);
            Vector3 up(0.0f, 0.0f, 1.0f);

            mCamera = new Camera(
                this,
                eye,
                target,
                up,
                Math::ToRadians(70.0f),
                10.0f,
                10000.0f);

            mNextBlock = 0;
            for(int i = 0; i < 20; i++)
            {
                SpawnWalls();
            }

            LoadObstaclePatterns("../Assets/Blocks/", OBSTACLE_PATTERN_SIZE);

            mNextObstacle = 0;
            for (int i = 0; i < OBSTACLES_WAVES_IN_SCREEN; i++)
            {
                SpawnObstacles();
            }

            break;
    }
}

void Game::RunLoop()
{
    while (mIsRunning)
    {
        // Calculate delta time in seconds
        float deltaTime = (SDL_GetTicks() - mTicksCount) / 1000.0f;
        if (deltaTime > 0.05f)
        {
            deltaTime = 0.05f;
        }

        mTicksCount = SDL_GetTicks();

        ProcessInput();
        UpdateGame(deltaTime);
        GenerateOutput();

        // Sleep to maintain frame rate
        int sleepTime = (1000 / FPS) - (SDL_GetTicks() - mTicksCount);
        if (sleepTime > 0)
        {
            SDL_Delay(sleepTime);
        }
    }
}

void Game::LoadObstaclePatterns(const std::string& dirName, const int nBlockPatterns)
{
    for (int n = 0; n < nBlockPatterns; n++)
    {
        // Load pattern file
        std::string fileName = dirName + std::to_string(n + 1) + ".txt";
        std::ifstream file(fileName);

        if (!file.is_open())
        {
            SDL_Log("Failed to open block pattern file: %s", fileName.c_str());
            continue;
        }

        std::string line;

        // Create vector to store pattern
        std::vector<BlockObstacleItem *> pattern;

        int i = 0;
        while (std::getline(file, line))
        {
            int j = 0;
            std::vector<int> row;
            for (char c : line)
            {
                if (c == 'A')
                {
                    // Create BlockObstacleItem with texture type 3 and coordinates i,j
                    auto* blockPattern = new BlockObstacleItem({3, i, j});
                    pattern.emplace_back(blockPattern);
                }
                else if (c == 'B')
                {
                    // Create BlockObstacleItem with texture type 4 and coordinates i,j
                    auto* blockPattern = new BlockObstacleItem({4, i, j});
                    pattern.emplace_back(blockPattern);
                }

                j++;
            }
            i++;
        }

        // Add pattern to map
        mObstaclePatterns.emplace_back(pattern);

        file.close();
    }
}

void Game::ProcessInput()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                Quit();
                break;
            case SDL_KEYDOWN:
                // Handle key press for UI screens
                if (!mUIStack.empty()) {
                    mUIStack.back()->HandleKeyPress(event.key.keysym.sym);
                }

                break;
        }
    }

    const Uint8* state = SDL_GetKeyboardState(nullptr);

    for (auto actor : mActors)
    {
        actor->ProcessInput(state);
    }
}

void Game::SpawnObstacles()
{
    // Guard against empty patterns
    if (mObstaclePatterns.empty())
    {
        return;
    }

    // Determine which pattern to use
    int patternIndex;

    if (mNextObstacle < mObstaclePatterns.size())
    {
        // Use patterns in order
        patternIndex = mNextObstacle;
    }
    else
    {
        // Use random pattern after all patterns have been used
        patternIndex = Random::GetIntRange(0, mObstaclePatterns.size() - 1);
    }

    // Get the selected pattern
    const std::vector<BlockObstacleItem*>& pattern = mObstaclePatterns[patternIndex];

    // Calculate X position for this obstacle wave (1000 units apart)
    float obstacleX = (mNextObstacle + 1) * OBSTACLE_PATTERN_GAP;

    // Spawn each block in the pattern
    for (BlockObstacleItem* blockItem : pattern)
    {
        // Create the obstacle
        BlockObstacle* obstacle = new BlockObstacle(this);

        // Set scale
        obstacle->SetScale(Vector3(OBSTACLE_SCALE, OBSTACLE_SCALE, OBSTACLE_SCALE));

        // Calculate position based on pattern grid coordinates
        // Y: horizontal offset (with -250 offset for centering)
        // Z: vertical offset (with 250 offset for centering)
        float posY = (blockItem->j * OBSTACLE_SCALE) - 250.0f;
        float posZ = 250.0f - (blockItem->i * OBSTACLE_SCALE);

        // Set position
        obstacle->SetPosition(Vector3(obstacleX, posY, posZ));

        // Set texture
        obstacle->SetTexture(blockItem->textureIndex);

        // Mark as exploding if texture index is 4
        if (blockItem->textureIndex == 4)
        {
            obstacle->SetExploding(true);
        }
    }

    // Increment counter
    mNextObstacle++;
}

void Game::SpawnWalls()
{
    Block* leftWall = new Block(this);
    leftWall->SetPosition(Vector3(mNextBlock * 500.0f, 500.0f, 0.0f));
    leftWall->SetScale(Vector3(500.0f, 500.0f, 500.0f));
    leftWall->SetTexture(0);

    Block* rightWall = new Block(this);
    rightWall->SetPosition(Vector3(mNextBlock * 500.0f, -500.0f, 0.0f));
    rightWall->SetScale(Vector3(500.0f, 500.0f, 500.0f));
    rightWall->SetTexture(0);

    Block* downWall = new Block(this);
    downWall->SetPosition(Vector3(mNextBlock * 500.0f, 0.0f, -500.0f));
    downWall->SetScale(Vector3(500.0f, 500.0f, 500.0f));
    downWall->SetTexture(5);

    Block* upWall = new Block(this);
    upWall->SetPosition(Vector3(mNextBlock * 500.0f, 0.0f, 500.0f));
    upWall->SetScale(Vector3(500.0f, 500.0f, 500.0f));
    upWall->SetTexture(6);

    mNextBlock++;
}

void Game::UpdateGame(float deltaTime)
{
    UpdateFade(deltaTime);

    if (mAudio) {
        mAudio->Update(deltaTime);
    }

    // Update all actors and pending actors
    if (!mIsPaused) {
        UpdateActors(deltaTime);

        if (mCamera && mShip) {
            mCamera->Update(deltaTime, mShip);
        }

        if (mShip && mShip->GetState() == ActorState::Active) {
            float shipX = mShip->GetPosition().x;
            float nextSpawn = mNextBlock * 500.0f;
            float lookAhead = 1000.0f;

            if (shipX + lookAhead >= nextSpawn)
            {
                SpawnWalls();
            }

            float nextObstacleSpawn = mNextObstacle * OBSTACLE_PATTERN_GAP;

            if (shipX + 2000.0f > nextObstacleSpawn)
            {
                SpawnObstacles();
            }

            mHUD->SetScore(mNextObstacle - 3);
            mHUD->SetHealth(mShip->GetHealth());
        }
    }


    // Update UI screens
    for (auto ui : mUIStack) {
        if (ui->GetState() == UIScreen::UIState::Active) {
            ui->Update(deltaTime);
        }
    }

    // Delete any UI that are closed
    auto iter = mUIStack.begin();
    while (iter != mUIStack.end()) {
        if ((*iter)->GetState() == UIScreen::UIState::Closing) {
            delete *iter;
            iter = mUIStack.erase(iter);
        } else {
            ++iter;
        }
    }
}

void Game::UpdateActors(float deltaTime)
{
    mUpdatingActors = true;
    for (auto actor : mActors)
    {
        actor->Update(deltaTime);
    }
    mUpdatingActors = false;

    for (auto pending : mPendingActors)
    {
        mActors.emplace_back(pending);
    }
    mPendingActors.clear();

    std::vector<Actor*> deadActors;
    for (auto actor : mActors)
    {
        if (actor->GetState() == ActorState::Destroy)
        {
            deadActors.emplace_back(actor);
        }
    }

    for (auto actor : deadActors)
    {
        delete actor;
    }
}

void Game::AddActor(Actor* actor)
{
    if (mUpdatingActors)
    {
        mPendingActors.emplace_back(actor);
    }
    else
    {
        mActors.emplace_back(actor);
    }
}

void Game::RemoveActor(Actor* actor)
{
    auto iter = std::find(mPendingActors.begin(), mPendingActors.end(), actor);
    if (iter != mPendingActors.end())
    {
        // Swap to end of vector and pop off (avoid erase copies)
        std::iter_swap(iter, mPendingActors.end() - 1);
        mPendingActors.pop_back();
    }

    iter = std::find(mActors.begin(), mActors.end(), actor);
    if (iter != mActors.end())
    {
        // Swap to end of vector and pop off (avoid erase copies)
        std::iter_swap(iter, mActors.end() - 1);
        mActors.pop_back();
    }
}

void Game::AddObstacle(BlockObstacle* obstacle)
{
    mObstacles.emplace_back(obstacle);
}

void Game::RemoveObstacle(BlockObstacle* obstacle)
{
    std::vector<class BlockObstacle*>::iterator it;
    it = std::find(mObstacles.begin(), mObstacles.end(), obstacle);

    if (it != mObstacles.end())
    {
        mObstacles.erase(it);
    }
}

void Game::GenerateOutput()
{
    // Clear back buffer
    mRenderer->Clear();

    // Draw all drawables
    mRenderer->Draw();

    // Swap front buffer and back buffer
    mRenderer->Present();
}

void Game::Shutdown()
{
    // Because ~Actor calls RemoveActor, have to use a different style loop
    while (!mActors.empty()) {
        delete mActors.back();
    }

    // Delete UI screens
    for (auto ui : mUIStack) {
        delete ui;
    }
    mUIStack.clear();

    // Delete obstacle patterns
    for (auto pattern : mObstaclePatterns) {
        for (auto obstacle : pattern) {
            delete obstacle;
        }
    }
    mObstaclePatterns.clear();

    // Delete renderer
    mRenderer->Shutdown();
    delete mRenderer;
    mRenderer = nullptr;

    delete mAudio;
    mAudio = nullptr;

    SDL_DestroyWindow(mWindow);
    SDL_Quit();
}

void Game::StartFadeTo(bool fadeOut, float dur, GameScene nextScene) {
    mNextScene = nextScene;
    mFading = true;
    mFadeTime = 0.0f;
    mFadeOut = fadeOut;
    mFadeDuration = dur;
}

void Game::UpdateFade(float deltaTime) {
    if (mFading)
    {
        mFadeTime += deltaTime;

        float t = Math::Clamp(mFadeTime / mFadeDuration, 0.0f, 1.0f);

        if (mFadeOut)
        {
            mFadeAlpha = t;

            mFadeRect->SetColor(Vector4(Color::Black, mFadeAlpha));

            if (t >= 1.0f)
            {
                SetScene(mNextScene);
                StartFadeTo(false, mFadeDuration, mNextScene);
            }

        } else {
            mFadeAlpha = 1.0f - t;

            mFadeRect->SetColor(Vector4(Color::Black, mFadeAlpha));

            if (t >= 1.0f)
            {
                mFadeAlpha = 0.0f;
                mFading = false;

                mFadeRect->SetColor(Vector4(Color::Black, 0.0f));
            }
        }
    }
}
