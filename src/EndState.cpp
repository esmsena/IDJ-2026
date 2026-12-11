#include "EndState.h"

#include "Camera.h"
#include "Game.h"
#include "GameData.h"
#include "GameObject.h"
#include "InputManager.h"
#include "SpriteRenderer.h"
#include "Text.h"
#include "TitleState.h"

namespace {
const int BACKGROUND_Z = -1;
const SDL_Color WHITE = {255, 255, 255, 255};
}

EndState::EndState() : State() {
    auto* background = new GameObject();
    background->AddComponent(new SpriteRenderer(
        *background, GameData::playerVictory ? "img/Win.png" : "img/Lose.png"));
    background->z = BACKGROUND_Z;
    AddObject(background);

    auto* instruction = new GameObject();
    instruction->AddComponent(new Text(*instruction, "font/neodgm.ttf", 32, Text::BLENDED,
                                       "Press SPACE to play again or ESC to quit", WHITE));
    instruction->box.SetCenter(Vec2(600.0f, 465.0f));
    AddObject(instruction);
}

EndState::~EndState() = default;

void EndState::LoadAssets() {
    backgroundMusic.Open(GameData::playerVictory ? "audio/endStateWin.ogg"
                                                 : "audio/endStateLose.ogg");
}

// A musica so toca aqui porque a StageState para a dela ao ser destruida.
void EndState::Start() {
    LoadAssets();
    Camera::pos = Vec2();
    StartArray();
    started = true;
    backgroundMusic.Play(-1);
}

void EndState::Pause() {}

void EndState::Resume() {}

void EndState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();
    if (input.KeyPress(ESCAPE_KEY) || input.QuitRequested()) {
        quitRequested = true;
        return;
    }

    if (input.KeyPress(SPACE_KEY)) {
        popRequested = true;
        Game::GetInstance().Push(new TitleState());
    }

    UpdateArray(dt);
}

void EndState::Render() {
    RenderArray();
}
