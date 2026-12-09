#include "common.h"

#include <algorithm>
#include <numeric>

int main() {
    const auto input = readKnapsack();
    const auto start = Clock::now();

    std::vector<int> order(input.masses.size());
    std::iota(order.begin(), order.end(), 0);
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) {
        // Сравниваем стоимость на килограмм через перекрёстное умножение.
        return static_cast<__int128>(input.prices[a]) * input.masses[b]
             > static_cast<__int128>(input.prices[b]) * input.masses[a];
    });

    Number mass = 0;
    std::vector<int> chosen;
    for (const int i : order) {
        if (input.masses[i] <= input.capacity - mass) {
            mass += input.masses[i];
            chosen.push_back(i + 1);
        }
    }
    std::sort(chosen.begin(), chosen.end());
    printResult(mass, input.massDecimals, chosen, Clock::now() - start);
}
