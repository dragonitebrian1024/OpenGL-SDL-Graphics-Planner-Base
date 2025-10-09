#include <vector>

#ifndef COLLISION_HPP
#define COLLISION_HPP
struct Vec2 { float x, y; 
    // Overload + operator
    Vec2 operator+(const Vec2& other) const {
        return Vec2{x + other.x, y + other.y};
    }

    // Overload += for in-place addition
    Vec2& operator+=(const Vec2& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
};

inline bool overlapOnAxis(const std::vector<Vec2>& polyA, 
                   const std::vector<Vec2>& polyB, 
                   Vec2 axis) {
    float minA = INFINITY, maxA = -INFINITY;
    float minB = INFINITY, maxB = -INFINITY;

    // Project A
    for (auto& p : polyA) {
        float proj = p.x * axis.x + p.y * axis.y;
        minA = std::min(minA, proj);
        maxA = std::max(maxA, proj);
    }
    // Project B
    for (auto& p : polyB) {
        float proj = p.x * axis.x + p.y * axis.y;
        minB = std::min(minB, proj);
        maxB = std::max(maxB, proj);
    }
    return !(maxA < minB || maxB < minA); // check overlap
}

inline bool polygonsCollide(const std::vector<Vec2>& polyA, 
                     const std::vector<Vec2>& polyB) {
    // check all edges of both polygons
    auto check = [&](const std::vector<Vec2>& poly1, const std::vector<Vec2>& poly2) {
        for (int i = 0; i < poly1.size(); i++) {
            Vec2 p1 = poly1[i];
            Vec2 p2 = poly1[(i + 1) % poly1.size()];
            Vec2 edge = { p2.x - p1.x, p2.y - p1.y };
            Vec2 axis = { -edge.y, edge.x }; // perpendicular
            if (!overlapOnAxis(poly1, poly2, axis)) return false;
        }
        return true;
    };
    return check(polyA, polyB) && check(polyB, polyA);
}
#endif