#include <iostream>
#include <cmath>
#include <optional>
#include <algorithm>

constexpr double EPSILON = 1e-9;

// 1. Стуктура вектора
struct Vector3D {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    Vector3D operator+(const Vector3D& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }

    Vector3D operator-(const Vector3D& other) const {
        return {x - other.x, y - other.y, z - other.z};
    }

    Vector3D operator*(double scalar) const {
        return {x * scalar, y * scalar, z * scalar};
    }

    // Скалярное произведение
    double dot(const Vector3D& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    // Векторное произведение
    Vector3D cross(const Vector3D& other) const {
        return {
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        };
    }

    double length() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    Vector3D normalized() const {
        double len = length();
        if (len < EPSILON) return {0.0, 0.0, 0.0};
        return {x / len, y / len, z / len};
    }
};

// 2. Класс прямой в 3D (задается точкой и направляющим вектором)
class Line3D {
public:
    Vector3D origin;
    Vector3D direction;

    Line3D(const Vector3D& orig, const Vector3D& dir)
        : origin(orig), direction(dir.normalized()) {}

};

// 3. Класс плоскости в 3D (уравнение Ax + By + Cz + D = 0)
class Plane {
public:
    Vector3D normal; // (A, B, C)
    double d;        // Свободный член D

    // Конструктор по точке на плоскости и вектору нормали
    Plane(const Vector3D& point, const Vector3D& norm) {
        normal = norm.normalized();
        d = -normal.dot(point);
    }
};

// 4. Метод пересечения двух плоскостей
std::optional<Line3D> intersectPlanes(const Plane& p1, const Plane& p2) {
    // Направляющий вектор линии пересечения
    Vector3D dir = p1.normal.cross(p2.normal);
    double dirLen = dir.length();

    // Если длина близка к нулю, плоскости параллельны или совпадают
    if (dirLen < EPSILON) {
        return std::nullopt;
    }

    // Ищем точку на прямой пересечения
    double absX = std::abs(dir.x);
    double absY = std::abs(dir.y);
    double absZ = std::abs(dir.z);

    Vector3D origin{0.0, 0.0, 0.0};

    if (absX >= absY && absX >= absZ) {
        origin.x = 0.0;
        origin.y = (p1.normal.z * p2.d - p2.normal.z * p1.d) / dir.x;
        origin.z = (p2.normal.y * p1.d - p1.normal.y * p2.d) / dir.x;
    } 
    else if (absY >= absX && absY >= absZ) {
        origin.x = (p2.normal.z * p1.d - p1.normal.z * p2.d) / dir.y;
        origin.y = 0.0;
        origin.z = (p1.normal.x * p2.d - p2.normal.x * p1.d) / dir.y;
    } 
    else {
        origin.x = (p1.normal.y * p2.d - p2.normal.y * p1.d) / dir.z;
        origin.y = (p2.normal.x * p1.d - p1.normal.x * p2.d) / dir.z;
        origin.z = 0.0;
    }

    return Line3D(origin, dir);
}

int main() {
    // Плоскость XY (z = 0): точка (0,0,0), нормаль (0,0,1)
    Plane plane1({0.0, 0.0, 0.0}, {0.0, 0.0, 1.0});

    // Наклонная плоскость x + z - 2 = 0: точка (2,0,0), нормаль (1,0,1)
    Plane plane2({2.0, 0.0, 0.0}, {1.0, 0.0, 1.0});

    auto intersection = intersectPlanes(plane1, plane2);

    if (intersection.has_value()) {
        const Line3D& line = intersection.value();
        std::cout <<"Прямая пересечения найдена:\n";
        std::cout <<"Точка: ("<< line.origin.x <<", "<< line.origin.y <<", "<< line.origin.z <<")\n";
        std::cout <<"Вектор: ("<< line.direction.x <<", "<< line.direction.y <<", "<< line.direction.z <<")\n";
    } else {
        std::cout <<"Плоскости параллельны или совпадают.\n";
    }

    return 0;
}