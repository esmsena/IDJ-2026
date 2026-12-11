#ifndef STAGE_STATE_H
#define STAGE_STATE_H

#include <memory>

#include "Music.h"
#include "State.h"

class TileSet;

class StageState : public State {
public:
    StageState();
    ~StageState() override;

    void LoadAssets() override;
    void Update(float dt) override;
    void Render() override;

    void Start() override;
    void Pause() override;
    void Resume() override;

private:
    void CheckCollisions();
    void CheckEndOfGame();

    TileSet* tileSet;
    Music backgroundMusic;
    std::weak_ptr<GameObject> playerObject;
    std::weak_ptr<GameObject> waveSpawner;
};

#endif
