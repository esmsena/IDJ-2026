#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <string>

#include "Component.h"
#include "Sound.h"
#include "Timer.h"

class Zombie : public Component {
public:
    explicit Zombie(GameObject& associated, int hitpoints = 100);
    ~Zombie() override;

    void Start() override;
    void Damage(int damage);
    void Update(float dt) override;
    void Render() override;
    void NotifyCollision(GameObject& other) override;

    static int zombieCounter;

private:
    void PlayAnimation(const std::string& name);

    int hitpoints;
    Sound deathSound;
    Sound hitSound;
    bool hit;
    bool facingLeft;
    Timer hitTimer;
    Timer deathTimer;
};

#endif
