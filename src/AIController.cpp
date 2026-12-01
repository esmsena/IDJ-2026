#include "AIController.h"

#include "Character.h"
#include "GameObject.h"

namespace {
const float REST_TIME = 1.5f;
// Perto o suficiente do destino para parar e atirar.
const float ARRIVAL_DISTANCE = 250.0f;
}

int AIController::npcCounter = 0;

AIController::AIController(GameObject& associated)
    : Component(associated), state(RESTING) {
    ++npcCounter;
}

AIController::~AIController() {
    --npcCounter;
}

int AIController::GetNpcCount() {
    return npcCounter;
}

void AIController::Update(float dt) {
    Character* character = associated.GetComponent<Character>();
    if (character == nullptr || Character::player == nullptr) {
        return;
    }

    if (state == RESTING) {
        restTimer.Update(dt);
        if (restTimer.Get() > REST_TIME) {
            destination = Character::player->GetPosition();
            state = MOVING;
        }
        return;
    }

    const Vec2 toDestination = destination - associated.box.GetCenter();
    if (toDestination.Magnitude() > ARRIVAL_DISTANCE) {
        character->Issue(Character::Command(Character::Command::MOVE,
                                            toDestination.x, toDestination.y));
        return;
    }

    const Vec2 target = Character::player->GetPosition();
    character->Issue(Character::Command(Character::Command::SHOOT, target.x, target.y));
    restTimer.Restart();
    state = RESTING;
}

void AIController::Render() {}
