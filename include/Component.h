#ifndef COMPONENT_H
#define COMPONENT_H

class GameObject;

class Component {
public:
    explicit Component(GameObject& associated) : associated(associated) {}
    virtual ~Component() = default;

    virtual void Start() {}
    virtual void Update(float dt) = 0;
    virtual void Render() = 0;
    virtual void NotifyCollision(GameObject&) {}

protected:
    GameObject& associated;
};

#endif
