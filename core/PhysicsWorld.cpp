#include "PhysicsWorld.hpp"
#include <algorithm>
#include <cmath>

namespace ZinoKino {

PhysicsWorld::PhysicsWorld(double gravityY)
    : gravityY_(gravityY) {}

void PhysicsWorld::clear() {
    objects_.clear();
}

void PhysicsWorld::addObject(const SimObject& obj) {
    SimObject copy = obj;
    if (copy.massKg <= 0.05) {
        copy.massKg = 0.05;
    }
    if (copy.radiusMeters <= 0.05) {
        copy.radiusMeters = 0.05;
    }
    objects_.push_back(copy);
}

void PhysicsWorld::step(double dt) {
    if (dt <= 0.0) {
        return;
    }

    // تقسيم الخطوة الزمنية للحفاظ على اتزان الفيزياء ومنع القفزات العشوائية في المشاهد
    const double maxSubStep = 1.0 / 60.0;
    int steps = static_cast<int>(std::ceil(dt / maxSubStep));
    steps = std::max(1, std::min(steps, 16));
    const double h = dt / static_cast<double>(steps);

    for (int s = 0; s < steps; ++s) {
        for (auto& obj : objects_) {
            if (!obj.active) {
                continue;
            }

            // تأثير الجاذبية فقط عند عدم ملامسة الأرض أو وجود سرعة رأسية
            double totalAccY = obj.acc.y;
            if (!obj.grounded || obj.vel.y > 0.0) {
                totalAccY += gravityY_;
            }

            obj.vel.x += obj.acc.x * h;
            obj.vel.y += totalAccY * h;
            obj.vel.z += obj.acc.z * h;

            // احتكاك خفيف ومتوازن حسب نوع الكيان
            const double damping = (obj.kind == EntityKind::Vehicle) ? 0.992 : 0.965;
            obj.vel.x *= damping;
            obj.vel.z *= damping;

            obj.pos.x += obj.vel.x * h;
            obj.pos.y += obj.vel.y * h;
            obj.pos.z += obj.vel.z * h;
        }

        resolveGroundAndCollisions(h);
    }
}

void PhysicsWorld::resolveGroundAndCollisions(double /*dt*/) {
    // مستوى الأرض الأساسي y = 0.0
    for (auto& obj : objects_) {
        if (!obj.active) {
            continue;
        }
        if (obj.pos.y <= 0.0) {
            obj.pos.y = 0.0;
            if (obj.vel.y < 0.0) {
                // ارتداد خفيف ومحسوب للكيانات الثقيلة أو الأجسام
                const double restitution = (obj.kind == EntityKind::PropOrObject) ? 0.15 : 0.0;
                obj.vel.y = -obj.vel.y * restitution;
                if (std::fabs(obj.vel.y) < 0.05) {
                    obj.vel.y = 0.0;
                }
            }
            obj.grounded = true;
        } else {
            obj.grounded = false;
        }
    }

    // تصادم متزن بين الكيانات يراعي الكتلة ونصف القطر
    const size_t n = objects_.size();
    for (size_t i = 0; i < n; ++i) {
        if (!objects_[i].active) {
            continue;
        }
        for (size_t j = i + 1; j < n; ++j) {
            if (!objects_[j].active) {
                continue;
            }

            SimObject& a = objects_[i];
            SimObject& b = objects_[j];

            double dx = b.pos.x - a.pos.x;
            double dy = b.pos.y - a.pos.y;
            double dz = b.pos.z - a.pos.z;
            double distSq = dx * dx + dy * dy + dz * dz;
            double minDist = a.radiusMeters + b.radiusMeters;

            if (distSq < minDist * minDist) {
                double dist = std::sqrt(distSq);
                if (dist < 1e-5) {
                    dx = 1.0;
                    dy = 0.0;
                    dz = 0.0;
                    dist = 1.0;
                }

                double nx = dx / dist;
                double ny = dy / dist;
                double nz = dz / dist;
                double overlap = minDist - dist;

                double invMassA = 1.0 / a.massKg;
                double invMassB = 1.0 / b.massKg;
                double invMassSum = invMassA + invMassB;

                a.pos.x -= nx * overlap * (invMassA / invMassSum);
                a.pos.y -= ny * overlap * (invMassA / invMassSum);
                a.pos.z -= nz * overlap * (invMassA / invMassSum);

                b.pos.x += nx * overlap * (invMassB / invMassSum);
                b.pos.y += ny * overlap * (invMassB / invMassSum);
                b.pos.z += nz * overlap * (invMassB / invMassSum);

                // فصل السرعة العمودية على خط التصادم بشكل واقعي
                double rvx = b.vel.x - a.vel.x;
                double rvy = b.vel.y - a.vel.y;
                double rvz = b.vel.z - a.vel.z;
                double velAlongNormal = rvx * nx + rvy * ny + rvz * nz;

                if (velAlongNormal < 0.0) {
                    const double bounce = 0.2;
                    double impulse = -(1.0 + bounce) * velAlongNormal / invMassSum;

                    a.vel.x -= impulse * invMassA * nx;
                    a.vel.y -= impulse * invMassA * ny;
                    a.vel.z -= impulse * invMassA * nz;

                    b.vel.x += impulse * invMassB * nx;
                    b.vel.y += impulse * invMassB * ny;
                    b.vel.z += impulse * invMassB * nz;
                }
            }
        }
    }
}

const std::vector<SimObject>& PhysicsWorld::objects() const {
    return objects_;
}

std::vector<SimObject>& PhysicsWorld::mutableObjects() {
    return objects_;
}

} // namespace ZinoKino
    
