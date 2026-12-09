#include "common.h"

struct Result {
    Number mass = 0;
    TotalPrice price = 0;
    std::vector<int> chosen;
};

void enumerate(const Knapsack& input, std::size_t i, Number mass, TotalPrice price,
               std::vector<int>& chosen, Result& best) {
    if (i == input.masses.size()) {
        if (price > best.price) {
            best = {mass, price, chosen};
        }
        return;
    }

    // Для каждого предмета перебираем два варианта: пропустить или взять.
    enumerate(input, i + 1, mass, price, chosen, best);
    if (input.masses[i] <= input.capacity - mass) {
        chosen.push_back(static_cast<int>(i) + 1);
        enumerate(input, i + 1, mass + input.masses[i], price + input.prices[i], chosen, best);
        chosen.pop_back();
    }
}

int main() {
    const auto input = readKnapsack();
    const auto start = Clock::now();

    Result best;
    std::vector<int> chosen;
    enumerate(input, 0, 0, 0, chosen, best);
    printResult(best.mass, input.massDecimals, best.chosen, Clock::now() - start);
}
