#pragma once
#include "WorldTypes.hpp"
#include <vector>
#include <string>

namespace ZinoKino {

struct SimObject {
    std::string id;
    std::string label;
    ActorType type = ActorType::Character;
    Vec3 pos{0.0, 0.0, 0.0};
    Vec3 vel{0.0, 0.0, 0.0};
    Vec3 acc{0.0, 0.0, 0.0};
    double mass = 70.0;
    double radius = 0.6;
    bool grounded = true;
};

class PhysicsWorld {
public:
    explicit PhysicsWorld(double gravityY = -9.81);

    void addObject(const SimObject& obj);
    void step(double dt);
    const std::vector<SimObject>& objects() const;

private:
    double gravityY_;
    std::vector<SimObject> objects_;

    void resolveGroundAndCollisions(double dt);
};

} // namespace ZinoKino
