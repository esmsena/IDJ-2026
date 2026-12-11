#include "WaveSpawner.h"

#include <cmath>
#include <cstdlib>

#include "AIController.h"
#include "Camera.h"
#include "Character.h"
#include "Game.h"
#include "GameObject.h"
#include "State.h"
#include "Zombie.h"

namespace {
// Um pouco alem da diagonal da tela, para o inimigo nascer fora de vista.
const float SPAWN_MARGIN = 100.0f;
const float TWO_PI = 6.2831853f;
}

WaveSpawner::WaveSpawner(GameObject& associated)
    : Component(associated), zombieCounter(0), currentWave(0) {
    // Curva de dificuldade: comeca espacado e depois chegam grupos juntos.
    waves.emplace_back(3, 2.0f);
    waves.push_back(Wave().Wait(2.0f).Zombies(2).Wait(3.0f).Zombies(3).Wait(2.0f).Npcs(1));
    waves.push_back(Wave().Wait(2.0f).Npcs(1).Wait(1.5f).Zombies(4).Wait(2.5f).Zombies(4)
                        .Wait(2.0f).Npcs(1));
    waves.push_back(Wave().Wait(2.0f).Zombies(6).Npcs(1).Wait(2.0f).Zombies(6).Npcs(2)
                        .Wait(1.5f).Zombies(8));
    LoadWave();
}

void WaveSpawner::Update(float dt) {
    zombieCooldownTimer.Update(dt);

    while (!taskQueue.empty()) {
        const Wave::Command task = taskQueue.front();
        if (task.type == Wave::Command::WAIT && zombieCooldownTimer.Get() < task.seconds) {
            break;
        }

        if (task.type == Wave::Command::SPAWN_ZOMBIE) {
            SpawnZombie();
            ++zombieCounter;
        } else if (task.type == Wave::Command::SPAWN_NPC) {
            SpawnNpc();
        }
        taskQueue.pop();
        zombieCooldownTimer.Restart();
    }

    // A proxima wave so comeca quando nao sobrar nenhum inimigo da atual.
    if (taskQueue.empty() && Zombie::zombieCounter == 0 && AIController::GetNpcCount() == 0) {
        ++currentWave;
        zombieCounter = 0;
        if (currentWave >= static_cast<int>(waves.size())) {
            associated.RequestDelete();
            return;
        }
        LoadWave();
    }
}

void WaveSpawner::Render() {}

void WaveSpawner::LoadWave() {
    for (const Wave::Command& command : waves[currentWave].commands) {
        taskQueue.push(command);
    }
    zombieCooldownTimer.Restart();
}

Vec2 WaveSpawner::SpawnPosition() const {
    int screenWidth = 0;
    int screenHeight = 0;
    SDL_GetRendererOutputSize(Game::GetInstance().GetRenderer(), &screenWidth, &screenHeight);

    const Vec2 halfScreen(screenWidth / 2.0f, screenHeight / 2.0f);
    const float distance = halfScreen.Magnitude() + SPAWN_MARGIN;
    const float angle = TWO_PI * static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
    return Camera::pos + halfScreen + Vec2(distance, 0.0f).Rotated(angle);
}

void WaveSpawner::SpawnZombie() {
    auto* zombie = new GameObject();
    zombie->AddComponent(new Zombie(*zombie));
    zombie->box.SetCenter(SpawnPosition());
    Game::GetInstance().GetCurrentState().AddObject(zombie);
}

void WaveSpawner::SpawnNpc() {
    auto* npc = new GameObject();
    npc->AddComponent(new Character(*npc, "img/NPC.png"));
    npc->AddComponent(new AIController(*npc));
    npc->box.SetCenter(SpawnPosition());
    Game::GetInstance().GetCurrentState().AddObject(npc);
}
