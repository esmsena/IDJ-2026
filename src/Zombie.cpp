#include "Zombie.h"

#include "Animation.h"
#include "Animator.h"
#include "Bullet.h"
#include "Character.h"
#include "Collider.h"
#include "GameObject.h"
#include "SpriteRenderer.h"

namespace {
const float SPEED = 100.0f;
const float HIT_DURATION = 0.5f;
const float CORPSE_DURATION = 5.0f;
}

int Zombie::zombieCounter = 0;

Zombie::Zombie(GameObject& associated, int hitpoints)
    : Component(associated), hitpoints(hitpoints), deathSound("audio/Dead.wav"),
      hitSound("audio/Hit0.wav"), hit(false), facingLeft(false) {
    ++zombieCounter;

    auto* renderer = new SpriteRenderer(associated, "img/Enemy.png", 3, 2);
    associated.AddComponent(renderer);

    auto* animator = new Animator(associated);
    animator->AddAnimation("walking", Animation(0, 3, 0.15f));
    animator->AddAnimation("walkingLeft", Animation(0, 3, 0.15f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("hit", Animation(4, 4, 0.0f));
    animator->AddAnimation("hitLeft", Animation(4, 4, 0.0f, SDL_FLIP_HORIZONTAL));
    animator->AddAnimation("dead", Animation(5, 5, 0.0f));
    animator->AddAnimation("deadLeft", Animation(5, 5, 0.0f, SDL_FLIP_HORIZONTAL));
    animator->SetAnimation("walking");
    associated.AddComponent(animator);
}

Zombie::~Zombie() {
    --zombieCounter;
}

void Zombie::Start() {
    associated.AddComponent(new Collider(associated, Vec2(0.6f, 0.8f)));
}

void Zombie::Damage(int damage) {
    if (hitpoints <= 0) return;

    hitpoints -= damage;
    hitSound.Play(1);

    if (hitpoints <= 0) {
        hit = false;
        deathTimer.Restart();
        PlayAnimation("dead");
        deathSound.Play(1);
        // Morto nao da dano nem "come" Bullets.
        if (Collider* collider = associated.GetComponent<Collider>()) {
            associated.RemoveComponent(collider);
        }
    } else {
        hit = true;
        hitTimer.Restart();
        PlayAnimation("hit");
    }
}

void Zombie::Update(float dt) {
    hitTimer.Update(dt);

    if (hitpoints <= 0) {
        deathTimer.Update(dt);
        if (deathTimer.Get() > CORPSE_DURATION) {
            associated.RequestDelete();
        }
        return;
    }

    if (Character::player != nullptr) {
        const Vec2 toPlayer = Character::player->GetPosition() - associated.box.GetCenter();
        const float step = SPEED * dt;
        if (toPlayer.Magnitude() > step) {
            associated.box += toPlayer.Normalized() * step;
            if (toPlayer.x != 0.0f) facingLeft = toPlayer.x < 0.0f;
        }
    }

    if (hit && hitTimer.Get() > HIT_DURATION) {
        hit = false;
    }
    PlayAnimation(hit ? "hit" : "walking");
}

void Zombie::Render() {}

void Zombie::NotifyCollision(GameObject& other) {
    if (Bullet* bullet = other.GetComponent<Bullet>()) {
        Damage(bullet->GetDamage());
    }
}

void Zombie::PlayAnimation(const std::string& name) {
    if (Animator* animator = associated.GetComponent<Animator>()) {
        animator->SetAnimation(facingLeft ? name + "Left" : name);
    }
}
