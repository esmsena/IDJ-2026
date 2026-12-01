#ifndef COLLISION_H
#define COLLISION_H

#include <algorithm>
#include <cmath>

#include "Rect.h"
#include "Vec2.h"

// Teste de colisao entre dois retangulos rotacionados (Separating Axis Theorem).
// Os angulos sao em radianos e a rotacao e em torno do centro de cada retangulo.
class Collision {
public:
    static bool IsColliding(const Rect& a, const Rect& b, float angleOfA, float angleOfB) {
        Vec2 cornersA[4];
        Vec2 cornersB[4];
        Corners(a, angleOfA, cornersA);
        Corners(b, angleOfB, cornersB);

        const Vec2 axes[4] = {
            Normal(cornersA[1] - cornersA[0]), Normal(cornersA[2] - cornersA[1]),
            Normal(cornersB[1] - cornersB[0]), Normal(cornersB[2] - cornersB[1]),
        };

        for (const Vec2& axis : axes) {
            float minA, maxA, minB, maxB;
            Project(cornersA, axis, minA, maxA);
            Project(cornersB, axis, minB, maxB);
            if (maxA < minB || maxB < minA) {
                return false;
            }
        }
        return true;
    }

private:
    static void Corners(const Rect& rect, float angle, Vec2 corners[4]) {
        const Vec2 center = rect.GetCenter();
        const Vec2 local[4] = {
            Vec2(rect.x, rect.y), Vec2(rect.x + rect.w, rect.y),
            Vec2(rect.x + rect.w, rect.y + rect.h), Vec2(rect.x, rect.y + rect.h),
        };
        for (int i = 0; i < 4; ++i) {
            corners[i] = (local[i] - center).Rotated(angle) + center;
        }
    }

    static Vec2 Normal(const Vec2& edge) {
        return Vec2(-edge.y, edge.x).Normalized();
    }

    static void Project(const Vec2 corners[4], const Vec2& axis, float& min, float& max) {
        min = max = corners[0].x * axis.x + corners[0].y * axis.y;
        for (int i = 1; i < 4; ++i) {
            const float projection = corners[i].x * axis.x + corners[i].y * axis.y;
            min = std::min(min, projection);
            max = std::max(max, projection);
        }
    }
};

#endif
