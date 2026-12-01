#ifndef WAVE_SPAWNER_H
#define WAVE_SPAWNER_H

#include <queue>
#include <vector>

#include "Component.h"
#include "Timer.h"
#include "Vec2.h"
#include "Wave.h"

class WaveSpawner : public Component {
public:
    explicit WaveSpawner(GameObject& associated);

    void Update(float dt) override;
    void Render() override;

private:
    void LoadWave();
    Vec2 SpawnPosition() const;
    void SpawnZombie();
    void SpawnNpc();

    int zombieCounter;
    std::vector<Wave> waves;
    Timer zombieCooldownTimer;
    int currentWave;
    std::queue<Wave::Command> taskQueue;
};

#endif
