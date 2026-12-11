#include "Character.h"

#include <algorithm>

#include "Animation.h"
#include "Animator.h"
#include "Bullet.h"
#include "Camera.h"
#include "Collider.h"
#include "Game.h"
#include "GameObject.h"
#include "Gun.h"
#include "SpriteRenderer.h"
#include "State.h"
#include "Zombie.h"

namespace {
const float DEATH_DURATION = 3.0f;
const float ZOMBIE_HIT_COOLDOWN = 1.0f;
const int ZOMBIE_DAMAGE = 10;

const Rect MAP_LIMITS(640.0f, 512.0f, 1280.0f, 1536.0f);

// Os NPCs nascem fora do mapa, entao so o movimento para longe dele e barrado.
float LimitMovement(float previous, float current, float min, float max) {
    if (current < min && current < previous) return std::min(previous, min);
    if (current > max && current > previous) return std::max(previous, max);
    return current;
}
}

Character* Character::player = nullptr;

Character::Character(GameObject& associated, const std::string& sprite)
    : Component(associated), linearSpeed(250.0f), hp(100), hitSound("audio/Hit1.wav"),
      deathSound("audio/Dead.wav"), facingLeft(false) {
    associated.AddComponent(new SpriteRenderer(associated, sprite, 3, 4));

    auto* animator = new Animator(associated);
    animator->AddAnimation("idle", Animation(6, 9, 0.2f));
    animator->AddAnimation("idleLeft", Animation(6, 9, 0.2f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("walking", Animation(0, 5, 0.1f));
    animator->AddAnimation("walkingLeft", Animation(0, 5, 0.1f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("dead", Animation(10, 11, 0.5f));
    animator->SetAnimation("idle");
    associated.AddComponent(animator);
}

Character::~Character() {
    if (player == this) {
        player = nullptr;
        Camera::Unfollow();
    }
}

void Character::Start() {
    State& state = Game::GetInstance().GetCurrentState();
    auto* gunObject = new GameObject();
    gunObject->AddComponent(new Gun(*gunObject, state.GetObjectPtr(&associated)));
    gun = state.AddObject(gunObject);

    associated.AddComponent(new Collider(associated, Vec2(0.6f, 0.9f)));
}

void Character::Update(float dt) {
    damageCooldown.Update(dt);
    speed = Vec2();

    while (!taskQueue.empty()) {
        const Command task = taskQueue.front();
        taskQueue.pop();

        if (hp <= 0) continue;

        if (task.type == Command::MOVE) {
            speed = task.pos.Normalized() * linearSpeed;
        } else if (const std::shared_ptr<GameObject> gunObject = gun.lock()) {
            if (Gun* gunComponent = gunObject->GetComponent<Gun>()) {
                gunComponent->Shoot(task.pos);
            }
        }
    }

    Rect& box = associated.box;
    const Vec2 previous(box.x, box.y);
    box += speed * dt;
    box.x = LimitMovement(previous.x, box.x, MAP_LIMITS.x, MAP_LIMITS.x + MAP_LIMITS.w - box.w);
    box.y = LimitMovement(previous.y, box.y, MAP_LIMITS.y, MAP_LIMITS.y + MAP_LIMITS.h - box.h);
    if (speed.x != 0.0f) facingLeft = speed.x < 0.0f;

    Animator* animator = associated.GetComponent<Animator>();
    if (hp <= 0) {
        if (animator != nullptr) animator->SetAnimation("dead");
        deathTimer.Update(dt);
        if (deathTimer.Get() > DEATH_DURATION) {
            associated.RequestDelete();
        }
    } else if (animator != nullptr) {
        const bool moving = speed.x != 0.0f || speed.y != 0.0f;
        const std::string name = moving ? "walking" : "idle";
        animator->SetAnimation(facingLeft ? name + "Left" : name);
    }
}

void Character::Render() {}

void Character::Issue(Command task) {
    taskQueue.push(task);
}

void Character::NotifyCollision(GameObject& other) {
    if (hp <= 0) return;

    if (Bullet* bullet = other.GetComponent<Bullet>()) {
        const bool isPlayer = this == player;
        if (bullet->targetsPlayer == isPlayer) {
            Damage(bullet->GetDamage());
        }
    } else if (other.GetComponent<Zombie>() != nullptr) {
        if (damageCooldown.Get() > ZOMBIE_HIT_COOLDOWN) {
            damageCooldown.Restart();
            Damage(ZOMBIE_DAMAGE);
        }
    }
}

Vec2 Character::GetPosition() const {
    return associated.box.GetCenter();
}

void Character::Damage(int damage) {
    hp -= damage;
    if (hp > 0) {
        hitSound.Play(1);
        return;
    }

    deathSound.Play(1);
    deathTimer.Restart();
    if (Collider* collider = associated.GetComponent<Collider>()) {
        associated.RemoveComponent(collider);
    }
    // Sem player, a camera para de seguir e os inimigos param de persegui-lo.
    if (player == this) {
        player = nullptr;
        Camera::Unfollow();
    }
}
