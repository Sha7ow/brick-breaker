#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

// 抽象基类 GameObject
class GameObject {
public:
    virtual void Update() = 0;   // 纯虚函数：更新
    virtual void Draw() const = 0;  // 纯虚函数：绘制
    virtual ~GameObject() {}     // 虚析构函数
};

#endif
