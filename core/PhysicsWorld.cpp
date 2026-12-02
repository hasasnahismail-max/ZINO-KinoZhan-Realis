#include "PhysicsWorld.hpp"
#include <cmath>

namespace ZinoKino {

PhysicsWorld::PhysicsWorld(double gravityY) : gravityY_(gravityY) {}

void PhysicsWorld::addObject(const SimObject& obj) {
    objects_.push_back(obj);
}

void PhysicsWorld::step(double dt) {
    if (dt <= 0.0) return;

    for (auto& o : objects_) {
        if (!o.grounded) {
            o.acc.y += gravityY_;
        }

        // شبه-أويلر (Semi-implicit Euler) لثبات أفضل في الحركة
        o.vel.x += o.acc.x * dt;
        o.vel.y += o.acc.y * dt;
        o.vel.z += o.acc.z * dt;

        o.pos.x += o.vel.x * dt;
        o.pos.y += o.vel.y * dt;
        o.pos.z += o.vel.z * dt;

        // تصفير التسارع بعد كل خطوة
        o.acc = {0.0, 0.0, 0.0};
    }

    resolveGroundAndCollisions(dt);
}

void PhysicsWorld::resolveGroundAndCollisions(double /*dt*/) {
    // مستوى الأرض الأساسي عند y = 0.0
    for (auto& o : objects_) {
        if (o.pos.y <= 0.0) {
            o.pos.y = 0.0;
            if (o.vel.y < 0.0) {
                o.vel.y = 0.0;
            }
            o.grounded = true;
        }
    }

    // تصادم كروي بسيط بين الأجسام لمنع التداخل الكامل
    for (size_t i = 0; i < objects_.size(); ++i) {
        for (size_t j = i + 1; j < objects_.size(); ++j) {
            auto& a = objects_[i];
            auto& b = objects_[j];

            double dx = b.pos.x - a.pos.x;
            double dy = b.pos.y - a.pos.y;
            double dz = b.pos.z - a.pos.z;
            double distSq = dx * dx + dy * dy + dz * dz;
            double minDist = a.radius + b.radius;

            if (distSq > 1e-9 && distSq < minDist * minDist) {
                double dist = std::sqrt(distSq);
                double overlap = (minDist - dist) * 0.5;
                double nx = dx / dist;
                double ny = dy / dist;
                double nz = dz / dist;

                a.pos.x -= nx * overlap;
                a.pos.y -= ny * overlap;
                a.pos.z -= nz * overlap;

                b.pos.x += nx * overlap;
                b.pos.y += ny * overlap;
                b.pos.z += nz * overlap;
            }
        }
    }
}

const std::vector<SimObject>& PhysicsWorld::objects() const {
    return objects_;
}

} // namespace ZinoKino
