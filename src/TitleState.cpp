#include "TitleState.h"

#include "Camera.h"
#include "Game.h"
#include "GameObject.h"
#include "InputManager.h"
#include "SpriteRenderer.h"
#include "StageState.h"
#include "Text.h"

namespace {
const int BACKGROUND_Z = -1;
const SDL_Color WHITE = {255, 255, 255, 255};
}

TitleState::TitleState() : State() {
    auto* background = new GameObject();
    background->AddComponent(new SpriteRenderer(*background, "img/Title.png"));
    background->z = BACKGROUND_Z;
    AddObject(background);

    auto* instruction = new GameObject();
    instruction->AddComponent(new Text(*instruction, "font/neodgm.ttf", 48, Text::BLENDED,
                                       "Press SPACE to start", WHITE, 0.5f));
    instruction->box.SetCenter(Vec2(600.0f, 440.0f));
    AddObject(instruction);
}

TitleState::~TitleState() = default;

void TitleState::LoadAssets() {}

void TitleState::Start() {
    LoadAssets();
    Camera::pos = Vec2();
    StartArray();
    started = true;
}

void TitleState::Pause() {}

// A fase deixa a camera onde o jogador estava.
void TitleState::Resume() {
    Camera::pos = Vec2();
}

void TitleState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();
    if (input.KeyPress(ESCAPE_KEY) || input.QuitRequested()) {
        quitRequested = true;
        return;
    }

    if (input.KeyPress(SPACE_KEY)) {
        Game::GetInstance().Push(new StageState());
    }

    UpdateArray(dt);
}

void TitleState::Render() {
    RenderArray();
}
