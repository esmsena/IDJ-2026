#ifndef AI_CONTROLLER_H
#define AI_CONTROLLER_H

#include "Component.h"
#include "Timer.h"
#include "Vec2.h"

class AIController : public Component {
public:
    explicit AIController(GameObject& associated);
    ~AIController() override;

    void Update(float dt) override;
    void Render() override;

    static int GetNpcCount();

private:
    enum AIState { MOVING, RESTING };

    static int npcCounter;

    AIState state;
    Timer restTimer;
    Vec2 destination;
};

#endif
