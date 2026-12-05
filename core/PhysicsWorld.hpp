#pragma once

#include "WorldTypes.hpp"
#include <string>
#include <vector>

namespace ZinoKino {

struct SimObject {
    std::string id;
    std::string label;
    EntityKind kind = EntityKind::Character;
    Vec3 pos{0.0, 0.0, 0.0};
    Vec3 vel{0.0, 0.0, 0.0};
    Vec3 acc{0.0, 0.0, 0.0};
    double massKg = 70.0;
    double radiusMeters = 0.6;
    bool grounded = true;
    bool active = true;
};

class PhysicsWorld {
public:
    explicit PhysicsWorld(double gravityY = -9.81);

    void clear();
    void addObject(const SimObject& obj);
    void step(double dt);

    const std::vector<SimObject>& objects() const;
    std::vector<SimObject>& mutableObjects();

private:
    double gravityY_;
    std::vector<SimObject> objects_;

    void resolveGroundAndCollisions(double dt);
};

} // namespace ZinoKino
