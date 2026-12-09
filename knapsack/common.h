#pragma once

#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using Number = std::int64_t;
using TotalPrice = __int128;
using Clock = std::chrono::steady_clock;

struct Knapsack {
    Number capacity;
    std::size_t massDecimals;
    std::vector<Number> masses;
    std::vector<Number> prices;
};

// Приводим десятичные числа к целым в общем масштабе.
inline std::size_t scaleDecimals(std::vector<std::string>& values) {
    std::vector<std::size_t> decimals;
    std::size_t maxDecimals = 0;
    for (auto& value : values) {
        const auto point = value.find('.');
        const auto count = point == std::string::npos ? 0 : value.size() - point - 1;
        if (point != std::string::npos) {
            value.erase(point, 1);
        }
        decimals.push_back(count);
        if (count > maxDecimals) {
            maxDecimals = count;
        }
    }
    for (std::size_t i = 0; i < values.size(); ++i) {
        values[i].append(maxDecimals - decimals[i], '0');
    }
    return maxDecimals;
}

inline Knapsack readKnapsack() {
    int itemCount;
    std::cin >> itemCount;
    std::vector<std::string> masses(itemCount + 1), prices(itemCount);
    std::cin >> masses.back();
    for (int i = 0; i < itemCount; ++i) {
        std::cin >> masses[i] >> prices[i];
    }

    const auto massDecimals = scaleDecimals(masses);
    scaleDecimals(prices);
    Knapsack input{std::stoll(masses.back()), massDecimals, {}, {}};
    for (int i = 0; i < itemCount; ++i) {
        input.masses.push_back(std::stoll(masses[i]));
        input.prices.push_back(std::stoll(prices[i]));
    }
    return input;
}

inline void printResult(Number mass, std::size_t decimals,
                        const std::vector<int>& chosen, Clock::duration elapsed) {
    auto massText = std::to_string(mass);
    if (decimals > 0) {
        if (massText.size() <= decimals) {
            massText.insert(0, decimals + 1 - massText.size(), '0');
        }
        massText.insert(massText.size() - decimals, 1, '.');
    }
    std::cout << "Загруженность рюкзака: " << massText << " кг\n";
    std::cout << "Выбрано: {";
    for (std::size_t i = 0; i < chosen.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << chosen[i];
    }
    const auto milliseconds = std::chrono::duration<double, std::milli>(elapsed).count();
    std::cout << "}\nВремя выполнения: " << std::fixed << std::setprecision(6)
              << milliseconds << " мс\n";
}
