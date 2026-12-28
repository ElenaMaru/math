#include <iostream>
#include <vector>
#include <array>
#include <cmath>
#include <iomanip>

struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;

    Vec3 operator+(const Vec3& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }
};

// Матрица ориентации 3x3
struct Mat3 {
    std::array<std::array<double, 3>, 3> m{};

    // Умножение матрицы на вектор (поворот)
    Vec3 operator*(const Vec3& v) const {
        return {
            m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z
        };
    }

    // Построение матрицы поворота по углам Эйлера (радианы, порядок ZYX: рыскание, тангаж, крен)
    static Mat3 fromEulerZYX(double yaw, double pitch, double roll) {
        double cy = std::cos(yaw),   sy = std::sin(yaw);
        double cp = std::cos(pitch), sp = std::sin(pitch);
        double cr = std::cos(roll),  sr = std::sin(roll);

        Mat3 res;
        res.m[0][0] = cy * cp;
        res.m[0][1] = cy * sp * sr - sy * cr;
        res.m[0][2] = cy * sp * cr + sy * sr;

        res.m[1][0] = sy * cp;
        res.m[1][1] = sy * sp * sr + cy * cr;
        res.m[1][2] = sy * sp * cr - cy * sr;

        res.m[2][0] = -sp;
        res.m[2][1] = cp * sr;
        res.m[2][2] = cp * cr;
        return res;
    }
};

// Перевод точки из локальной СК в глобальную
Vec3 transformToGlobal(const Vec3& localPoint, const Mat3& orientation, const Vec3& originOffset) {
    return originOffset + (orientation * localPoint);
}

int main() {
    // 1. Моделирование траектории в локальной СК (бросок тела под углом в плоскости XZ)
    const double v0 = 50.0;        // начальная скорость, м/с
    const double angle = 0.785398; // угол броска 45 град (в радианах)
    const double g = 9.81;         // ускорение свободного падения, м/с^2
    const double dt = 0.5;         // шаг по времени, с

    std::vector<Vec3> localTrajectory;
    for (double t = 0.0; t <= 5.0; t += dt) {
        double x = v0 * std::cos(angle) * t;
        double y = 0.0; // полет строго в локальной плоскости XZ
        double z = v0 * std::sin(angle) * t - 0.5 * g * t * t;
        if (z < 0.0 && t > 0.0) break; // остановка при падении на условную поверхность
        localTrajectory.push_back({x, y, z});
    }

    // 2. Задаем положение и ориентацию локальной СК относительно глобальной
    Vec3 localOrigin = {100.0, 200.0, 15.0}; // смещение начала координат (м)
    // Поворот локальной СК: рыскание 30°, тангаж 15°, крен 0°
    double degToRad = 3.14159265358979323846 / 180.0;
    Mat3 orientation = Mat3::fromEulerZYX(30.0 * degToRad, 15.0 * degToRad, 0.0);

    // 3. Переводим всю траекторию в глобальную СК и выводим результат
    std::cout << std::fixed << std::setprecision(2);
    std::cout <<"t (c) | Локальная СК (X, Y, Z)    | Глобальная СК (X, Y, Z)\n";
    std::cout <<"-----------------------------------------------------------------\n";

    for (size_t i = 0; i < localTrajectory.size(); ++i) {
        Vec3 pLoc = localTrajectory[i];
        Vec3 pGlob = transformToGlobal(pLoc, orientation, localOrigin);

        std::cout << std::setw(5) << i * dt <<" | "
<<"("<< std::setw(6) << pLoc.x <<", "<< std::setw(6) << pLoc.y <<", "<< std::setw(6) << pLoc.z <<") | "
<<"("<< std::setw(7) << pGlob.x <<", "<< std::setw(7) << pGlob.y <<", "<< std::setw(7) << pGlob.z <<")\n";
    }

    return 0;
}
