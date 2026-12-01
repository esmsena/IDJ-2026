#ifndef CHARACTER_H
#define CHARACTER_H

#include <memory>
#include <queue>
#include <string>

#include "Component.h"
#include "Sound.h"
#include "Timer.h"
#include "Vec2.h"

class Character : public Component {
public:
    class Command {
    public:
        enum CommandType { MOVE, SHOOT };

        Command(CommandType type, float x, float y) : type(type), pos(x, y) {}

        CommandType type;
        Vec2 pos;
    };

    Character(GameObject& associated, const std::string& sprite);
    ~Character() override;

    void Start() override;
    void Update(float dt) override;
    void Render() override;
    void Issue(Command task);
    void NotifyCollision(GameObject& other) override;
    Vec2 GetPosition() const;

    static Character* player;

private:
    void Damage(int damage);

    std::weak_ptr<GameObject> gun;
    std::queue<Command> taskQueue;
    Vec2 speed;
    float linearSpeed;
    int hp;
    Timer deathTimer;
    Timer damageCooldown;
    Sound hitSound;
    Sound deathSound;
    bool facingLeft;
};

#endif
