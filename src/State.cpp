#include "State.h"

#include <algorithm>

#include "GameObject.h"

State::State() : popRequested(false), quitRequested(false), started(false) {}

State::~State() {
    objectArray.clear();
}

std::weak_ptr<GameObject> State::AddObject(GameObject* gameObject) {
    std::shared_ptr<GameObject> object(gameObject);
    objectArray.push_back(object);
    if (started) {
        object->Start();
    }
    return std::weak_ptr<GameObject>(object);
}

std::weak_ptr<GameObject> State::GetObjectPtr(GameObject* gameObject) {
    for (const auto& object : objectArray) {
        if (object.get() == gameObject) {
            return std::weak_ptr<GameObject>(object);
        }
    }
    return std::weak_ptr<GameObject>();
}

bool State::PopRequested() const {
    return popRequested;
}

bool State::QuitRequested() const {
    return quitRequested;
}

void State::StartArray() {
    for (std::size_t index = 0; index < objectArray.size(); ++index) {
        objectArray[index]->Start();
    }
}

void State::UpdateArray(float dt) {
    for (std::size_t index = 0; index < objectArray.size(); ++index) {
        objectArray[index]->Update(dt);
    }
}

void State::RenderArray() {
    std::vector<GameObject*> renderOrder;
    renderOrder.reserve(objectArray.size());
    for (const auto& object : objectArray) {
        renderOrder.push_back(object.get());
    }

    // Quem esta mais abaixo na tela fica na frente; z separa fundo e mapa do resto.
    std::stable_sort(renderOrder.begin(), renderOrder.end(),
                     [](const GameObject* first, const GameObject* second) {
                         if (first->z != second->z) return first->z < second->z;
                         return first->GetSortY() < second->GetSortY();
                     });

    for (GameObject* object : renderOrder) {
        object->Render();
    }
}
