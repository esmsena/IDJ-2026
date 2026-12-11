#ifndef STATE_H
#define STATE_H

#include <memory>
#include <vector>

class GameObject;

class State {
public:
    State();
    virtual ~State();

    virtual void LoadAssets() = 0;
    virtual void Update(float dt) = 0;
    virtual void Render() = 0;

    virtual void Start() = 0;
    virtual void Pause() = 0;
    virtual void Resume() = 0;

    virtual std::weak_ptr<GameObject> AddObject(GameObject* gameObject);
    virtual std::weak_ptr<GameObject> GetObjectPtr(GameObject* gameObject);

    bool PopRequested() const;
    bool QuitRequested() const;

    State(const State&) = delete;
    State& operator=(const State&) = delete;

protected:
    virtual void StartArray();
    virtual void UpdateArray(float dt);
    virtual void RenderArray();

    bool popRequested;
    bool quitRequested;
    bool started;
    std::vector<std::shared_ptr<GameObject>> objectArray;
};

#endif
