#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

class GameObject {
public:
    virtual void Update() = 0;
    virtual void Draw() const = 0;
    virtual ~GameObject() {}
};

#endif
