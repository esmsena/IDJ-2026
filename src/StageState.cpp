#include "StageState.h"

#include "Camera.h"
#include "Character.h"
#include "Collider.h"
#include "Collision.h"
#include "EndState.h"
#include "Game.h"
#include "GameData.h"
#include "GameObject.h"
#include "InputManager.h"
#include "PlayerController.h"
#include "SpriteRenderer.h"
#include "TileMap.h"
#include "TileSet.h"
#include "WaveSpawner.h"
#include "Zombie.h"

namespace {
const int BACKGROUND_Z = -2;
const int MAP_Z = -1;
}

StageState::StageState() : State(), tileSet(nullptr) {
    auto* background = new GameObject();
    auto* backgroundRenderer = new SpriteRenderer(*background, "img/Background.png");
    backgroundRenderer->SetCameraFollower(true);
    background->AddComponent(backgroundRenderer);
    background->z = BACKGROUND_Z;
    AddObject(background);

    tileSet = new TileSet(64, 64, "img/Tileset.png");
    auto* map = new GameObject();
    map->AddComponent(new TileMap(*map, "map/map.txt", tileSet));
    map->z = MAP_Z;
    AddObject(map);

    auto* character = new GameObject();
    character->AddComponent(new Character(*character, "img/Player.png"));
    character->AddComponent(new PlayerController(*character));
    character->box.x = 1280.0f;
    character->box.y = 1280.0f;
    playerObject = AddObject(character);
    Camera::Follow(character);

    auto* spawner = new GameObject();
    spawner->AddComponent(new WaveSpawner(*spawner));
    waveSpawner = AddObject(spawner);
}

StageState::~StageState() = default;

void StageState::LoadAssets() {
    backgroundMusic.Open("audio/BGM.wav");
}

void StageState::Start() {
    LoadAssets();
    StartArray();
    started = true;
    backgroundMusic.Play(-1);
}

void StageState::Pause() {}

void StageState::Resume() {}

void StageState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();
    if (input.QuitRequested()) {
        quitRequested = true;
        return;
    }
    if (input.KeyPress(ESCAPE_KEY)) {
        popRequested = true;
        return;
    }

    if (input.KeyPress(SPACE_KEY)) {
        auto* zombie = new GameObject();
        zombie->AddComponent(new Zombie(*zombie));
        zombie->box.x = input.GetMouseX() + Camera::pos.x - zombie->box.w / 2.0f;
        zombie->box.y = input.GetMouseY() + Camera::pos.y - zombie->box.h / 2.0f;
        AddObject(zombie);
    }

    UpdateArray(dt);
    Camera::Update(dt);
    CheckCollisions();

    for (std::size_t index = 0; index < objectArray.size();) {
        if (objectArray[index]->IsDead()) {
            objectArray.erase(objectArray.begin() + static_cast<long>(index));
        } else {
            ++index;
        }
    }

    CheckEndOfGame();
}

void StageState::Render() {
    RenderArray();
}

// Cada par de objetos com Collider e testado uma unica vez (j comeca depois de i).
void StageState::CheckCollisions() {
    std::vector<GameObject*> colliding;
    for (const auto& object : objectArray) {
        if (object->GetComponent<Collider>() != nullptr) {
            colliding.push_back(object.get());
        }
    }

    for (std::size_t i = 0; i < colliding.size(); ++i) {
        for (std::size_t j = i + 1; j < colliding.size(); ++j) {
            GameObject* first = colliding[i];
            GameObject* second = colliding[j];
            // Busca o Collider de novo: uma colisao anterior pode te-lo removido.
            Collider* firstCollider = first->GetComponent<Collider>();
            Collider* secondCollider = second->GetComponent<Collider>();
            if (firstCollider == nullptr || secondCollider == nullptr ||
                first->IsDead() || second->IsDead()) {
                continue;
            }

            const float firstAngle = static_cast<float>(first->angleDeg) / RAD_TO_DEG;
            const float secondAngle = static_cast<float>(second->angleDeg) / RAD_TO_DEG;
            if (Collision::IsColliding(firstCollider->box, secondCollider->box,
                                       firstAngle, secondAngle)) {
                first->NotifyCollision(*second);
                second->NotifyCollision(*first);
            }
        }
    }
}

void StageState::CheckEndOfGame() {
    if (playerObject.expired()) {
        GameData::playerVictory = false;
    } else if (waveSpawner.expired() && Character::player != nullptr) {
        GameData::playerVictory = true;
    } else {
        return;
    }

    popRequested = true;
    Game::GetInstance().Push(new EndState());
}
