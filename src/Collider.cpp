#include "Collider.h"

#include "GameObject.h"

#ifdef DEBUG
#include "Camera.h"
#include "Game.h"
#endif

Collider::Collider(GameObject& associated, Vec2 scale, Vec2 offset)
    : Component(associated), scale(scale), offset(offset) {}

void Collider::Start() {
    Update(0.0f);
}

void Collider::Update(float) {
    box = associated.box;
    box.w *= scale.x;
    box.h *= scale.y;
    const float angle = static_cast<float>(associated.angleDeg) / RAD_TO_DEG;
    box.SetCenter(associated.box.GetCenter() + offset.Rotated(angle));
}

// Desenha a caixa de colisao (ja rotacionada) quando compilado com DEBUG.
void Collider::Render() {
#ifdef DEBUG
    const Vec2 center = box.GetCenter();
    const float angle = static_cast<float>(associated.angleDeg) / RAD_TO_DEG;
    const Vec2 corners[4] = {
        Vec2(box.x, box.y), Vec2(box.x + box.w, box.y),
        Vec2(box.x + box.w, box.y + box.h), Vec2(box.x, box.y + box.h),
    };

    SDL_Point points[5];
    for (int i = 0; i < 4; ++i) {
        const Vec2 point = (corners[i] - center).Rotated(angle) + center - Camera::pos;
        points[i] = {static_cast<int>(point.x), static_cast<int>(point.y)};
    }
    points[4] = points[0];

    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawLines(renderer, points, 5);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
#endif
}

void Collider::SetScale(Vec2 newScale) {
    scale = newScale;
}

void Collider::SetOffset(Vec2 newOffset) {
    offset = newOffset;
}
