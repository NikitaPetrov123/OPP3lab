// OPP3lab.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <omp.h>

using namespace std;

struct Point3D { // Определение структуры для 3D-точки с координатами x, y и z
    float x, y, z;
};

// Установите этот макрос в 1 для параллельного выполнения и в 0 для последовательного
#define USE_PARALLEL 1

// Функция для последовательной проекции точек на плоскость
void projectPointsSequential(const vector<Point3D>& points, vector<pair<float, float>>& projectedPoints, float a, float b, float c, float d) {
    for (const auto& point : points) {
        float denominator = a * point.x + b * point.y + c * point.z - d; // Вычисление знаменателя
        if (denominator != 0) { // Проверка, что знаменатель не равен нулю
            float t = (d - (a * point.x + b * point.y + c * point.z)) / (a * a + b * b + c * c); // Вычисление t
            float x_prime = point.x + a * t; // Проекция x-координаты
            float y_prime = point.y + b * t; // Проекция y-координаты
            projectedPoints.emplace_back(x_prime, y_prime); // Добавление проекций в вектор projectedPoints
        }
    }
}

// Функция для параллельной проекции точек на плоскость
void projectPointsParallel(const vector<Point3D>& points, vector<pair<float, float>>& projectedPoints, float a, float b, float c, float d) {
#pragma omp parallel
    {
        vector<pair<float, float>> localProjectedPoints; // Локальный вектор для хранения проекций текущего потока

#pragma omp for // Разделение цикла между потоками
        for (size_t i = 0; i < points.size(); ++i) { // Получение текущей точки по индексу
            const auto& point = points[i]; // Автоматически определяем тип переменной/обращение к элементу массива по индексу
            float denominator = a * point.x + b * point.y + c * point.z - d; // Вычисление знаменателя
            if (denominator != 0) { // Проверка, что знаменатель не равен нулю
                float t = (d - (a * point.x + b * point.y + c * point.z)) / (a * a + b * b + c * c); // Вычисление t
                float x_prime = point.x + a * t; // Проекция x-координаты
                float y_prime = point.y + b * t; // Проекция y-координаты
                localProjectedPoints.emplace_back(x_prime, y_prime); // Добавление проекций в локальный вектор
            }
        }
#pragma omp critical
        {
            projectedPoints.insert(projectedPoints.end(), localProjectedPoints.begin(), localProjectedPoints.end()); // Объединение данных из разных источников или для накопления результатов в одном контейнере
        }
    }
}

int main() {
    const int numPoints = 100000000;
    vector<Point3D> points(numPoints);
    for (int i = 0; i < numPoints; ++i) {
        points[i] = { static_cast<float>(rand() % 100), static_cast<float>(rand() % 100), static_cast<float>(rand() % 10 + 1) };
    }
    vector<pair<float, float>> projectedPoints;
    auto start = chrono::high_resolution_clock::now();

    // Установка количества потоков
    omp_set_num_threads(120);

    // Параметры плоскости ax + by + cz = d
    float a = 1.0f, b = 1.0f, c = 1.0f, d = 50.0f;

#if USE_PARALLEL
    projectPointsParallel(points, projectedPoints, a, b, c, d);
#else
    projectPointsSequential(points, projectedPoints, a, b, c, d);
#endif

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end - start;

#if USE_PARALLEL
    cout << "Parallel execution time: " << elapsed.count() << " seconds\n";
#else
    cout << "Sequential execution time: " << elapsed.count() << " seconds\n";
#endif

    return 0;
}

