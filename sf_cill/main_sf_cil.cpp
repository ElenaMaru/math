#include <iostream>
#include <cmath>
#include <vector>
#include <iomanip>

// Структура 3D вектора
struct Vector3D {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    // Методы операторов
    Vector3D operator-(const Vector3D& other) const { return {x - other.x, y - other.y, z - other.z}; }
    Vector3D operator+(const Vector3D& other) const { return {x + other.x, y + other.y, z + other.z}; }
    Vector3D operator*(double scalar) const { return {x * scalar, y * scalar, z * scalar}; }

    // Скалярное произведение
    double dot(const Vector3D& other) const { return x * other.x + y * other.y + z * other.z; }
    // Длина вектора
    double length() const { return std::sqrt(x * x + y * y + z * z); }
};

// Абстрактный класс параметрической поверхности
class ParametricSurface {
public:
    // Виртуальный деструктор
    virtual ~ParametricSurface() = default;

    // Возвращает точку на поверхности по параметрам (u, v)
    virtual Vector3D evaluate(double u, double v) const = 0;

    // Возвращает первые производные (касательные векторы) Ru и Rv
    virtual void getDerivatives(double u, double v, Vector3D& Ru, Vector3D& Rv) const = 0;

    // Возвращает вторые производные Ruu, Rvv, Ruv (в методе Ньютона)
    virtual void getSecondDerivatives(double u, double v, Vector3D& Ruu, Vector3D& Rvv, Vector3D& Ruv) const = 0;
};

// Пример 1 поверхности: Сфера радиуса R с центром в начале координат
// u в диапазоне [0, pi] (широта), v в диапазоне [0, 2*pi] (долгота)
class SphereSurface : public ParametricSurface {
private:
    double radius_;
public:
    explicit SphereSurface(double radius) : radius_(radius) {}

    Vector3D evaluate(double u, double v) const override {
        return {
            radius_ * std::sin(u) * std::cos(v),
            radius_ * std::sin(u) * std::sin(v),
            radius_ * std::cos(u)
        };
    }

    void getDerivatives(double u, double v, Vector3D& Ru, Vector3D& Rv) const override {
        Ru = { radius_ * std::cos(u) * std::cos(v), radius_ * std::cos(u) * std::sin(v), -radius_ * std::sin(u) };
        Rv = { -radius_ * std::sin(u) * std::sin(v), radius_ * std::sin(u) * std::cos(v), 0.0 };
    }

    void getSecondDerivatives(double u, double v, Vector3D& Ruu, Vector3D& Rvv, Vector3D& Ruv) const override {
        Ruu = { -radius_ * std::sin(u) * std::cos(v), -radius_ * std::sin(u) * std::sin(v), -radius_ * std::cos(u) };
        Rvv = { -radius_ * std::sin(u) * std::cos(v), -radius_ * std::sin(u) * std::sin(v), 0.0 };
        Ruv = { -radius_ * std::cos(u) * std::sin(v),  radius_ * std::cos(u) * std::cos(v), 0.0 };
    }
};

// Пример 2 поверхности: Прямой круговой цилиндр радиуса R с центром в начале координат высота от 0 до H
// v в диапазоне [0, H] (высота), u в диапазоне [0, 2*pi]
class CillSurface : public ParametricSurface {
private:
    double radius_;
    double h_;
public:
    explicit CillSurface(double radius, double h) : radius_(radius), h_(h) {}

    Vector3D evaluate(double u, double v) const override {
        return {
            radius_ * std::cos(u),
            radius_ * std::sin(u),
            v
        };
    }

    void getDerivatives(double u, double v, Vector3D& Ru, Vector3D& Rv) const override {
        Ru = { -radius_ * std::sin(u), radius_ * std::cos(u), 0.0 };
        Rv = { 0.0, 0.0, 1.0 };
    }

    void getSecondDerivatives(double u, double v, Vector3D& Ruu, Vector3D& Rvv, Vector3D& Ruv) const override {
        Ruu = { -radius_ * std::cos(u), -radius_ * std::sin(u) , 0.0};
        Rvv = { 0.0, 0.0, 0.0 };
        Ruv = { 0.0, 0.0, 0.0 };
    }
};

// Класс для геометрических расчетов
class DistanceSolver {
public:
    // Структура результата работы алгоритма
    struct Result {
        double u = 0.0;
        double v = 0.0;
        double distance = 0.0;
        bool converged = false; // Признак сходимости алгоритма
    };

    // Метод поиска проекции точки на поверхность методом Ньютона
    static Result findClosestPoint(const ParametricSurface& surface, const Vector3D& P, 
                                   double u_start, double v_start, 
                                   int max_iterations = 100, double tolerance = 1e-7) 
    {
        Result res;
        double u = u_start;
        double v = v_start;
        res.converged = false; 

        for (int iter = 0; iter < max_iterations; ++iter) {
            Vector3D R = surface.evaluate(u, v);
            Vector3D r = R - P; // Вектор от заданной точки до текущей точки на поверхности

            Vector3D Ru, Rv;
            // Первые частные производные
            surface.getDerivatives(u, v, Ru, Rv);

            // Вычисляем значения уравнений нашей системы
            double f = r.dot(Ru);
            double g = r.dot(Rv);

            // Критерий останова: если проекция почти ортогональна касательным, нашли экстремум
            if (std::abs(f) < tolerance && std::abs(g) < tolerance) {
                res.converged = true;
                break;
            }

            Vector3D Ruu, Rvv, Ruv;
            // Вторые частные производные
            surface.getSecondDerivatives(u, v, Ruu, Rvv, Ruv);

            // Элементы матрицы Якоби 
            double J11 = Ru.dot(Ru) + r.dot(Ruu);
            double J12 = Ru.dot(Rv) + r.dot(Ruv);
            double J21 = J12;                     
            double J22 = Rv.dot(Rv) + r.dot(Rvv);

            // Определитель матрицы Якоби
            double det = J11 * J22 - J12 * J21;

            // Защита от деления на ноль (особые точки поверхности)
            if (std::abs(det) < 1e-12) {
                break; 
            }

            // Вычисление поправки по правилу Крамера
            double delta_u = (f * J22 - g * J12) / det;
            double delta_v = (J11 * g - J21 * f) / det;

            // Шаг Ньютона (J * delta = -F)
            u -= delta_u;
            v -= delta_v;

            // Проверка на затухание шага
            if (std::sqrt(delta_u * delta_u + delta_v * delta_v) < tolerance) {
                res.converged = true;
                break;
            }
        }

        res.u = u;
        res.v = v;
        res.distance = (surface.evaluate(u, v) - P).length();
        return res;
    }
};

int main() {
    // Создаем сферу радиуса 10.0
    SphereSurface sphere(10.0);

    // Задаем внешнюю точку пространства P(15, 0, 0)
    // Аналитически: ближайшая точка на сфере должна иметь координаты (10, 0, 0), а расстояние должно быть равно 3.0
    Vector3D P{15.0, 0.0, 0.0};

    // Задаем начальное приближение (угадывание). Метод Ньютона локально сходящийся.
    // u = 1.0 (примерно 57 градусов), v = 0.5 (примерно 28 градусов)
    double u_init = 1.0;
    double v_init = 0.5;

    std::cout <<"Поиск ближайшей точки для P(15, 0, 0) на сфере R=10...\n";

    DistanceSolver::Result result = DistanceSolver::findClosestPoint(sphere, P, u_init, v_init);

    if (result.converged) {
        Vector3D closest_pt = sphere.evaluate(result.u, result.v);
        std::cout <<"Алгоритм сошелся.\n";
        std::cout <<"Найденные параметры поверхности: u = "<< result.u <<", v = "<< result.v <<"\n";
        std::cout <<"Координаты ближайшей точки на поверхности: ("
<< closest_pt.x <<", "<< closest_pt.y <<", "<< closest_pt.z <<")\n";
        std::cout <<"Минимальное расстояние: "<< result.distance <<"\n";
    } else {
        std::cout <<"Алгоритм не сошелся. Необходимо изменить начальное приближение.\n";
    }
    std::cout <<"=============================================\n";
    


    // Создаем цилиндр радиуса 10.0, высотой 5.0
    CillSurface cill(10.0, 5.0);

    // Задаем внешнюю точку пространства P(15, 3, 1)
    Vector3D Pc{15.0, 3.0, 1.0};

    // Задаем начальное приближение (угадывание). Метод Ньютона локально сходящийся.
    // u = 1.0 (примерно 57 градусов), v = 3.5 (меньше высоты)
    double u_init1 = 1.0;
    double v_init1 = 3.5;

    std::cout <<"Поиск ближайшей точки для P(15, 3, 1) на цилиндре R=10 h=5...\n";

    DistanceSolver::Result result_c = DistanceSolver::findClosestPoint(cill, Pc, u_init1, v_init1);

    if (result_c.converged) {
        Vector3D closest_ptc = cill.evaluate(result_c.u, result_c.v);
        std::cout <<"Алгоритм сошелся.\n";
        std::cout <<"Найденные параметры поверхности: u = "<< result_c.u <<", v = "<< result_c.v <<"\n";
        std::cout <<"Координаты ближайшей точки на поверхности: ("
<< closest_ptc.x <<", "<< closest_ptc.y <<", "<< closest_ptc.z <<")\n";
        std::cout <<"Минимальное расстояние: "<< result_c.distance <<"\n";
    } else {
        std::cout <<"Алгоритм не сошелся. Необходимо изменить начальное приближение.\n";
    }


    return 0;
}
