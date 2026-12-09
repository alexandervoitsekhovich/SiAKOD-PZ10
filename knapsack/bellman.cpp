#include "common.h"

#include <algorithm>
#include <map>

int main() {
    const auto input = readKnapsack();
    const auto start = Clock::now();
    const int itemCount = static_cast<int>(input.masses.size());

    // dp[i][mass] — максимальная стоимость при точной массе mass из первых i предметов.
    std::vector<std::map<Number, TotalPrice>> dp(itemCount + 1);
    dp[0][0] = 0;
    for (int i = 0; i < itemCount; ++i) {
        dp[i + 1] = dp[i];
        for (const auto& [mass, price] : dp[i]) {
            if (input.masses[i] <= input.capacity - mass) {
                auto& best = dp[i + 1][mass + input.masses[i]];
                best = std::max(best, price + input.prices[i]);
            }
        }
    }

    const auto best = std::max_element(dp.back().begin(), dp.back().end(),
        [](const auto& a, const auto& b) { return a.second < b.second; });
    Number mass = best->first;
    std::vector<int> chosen;
    for (int i = itemCount; i > 0; --i) {
        const auto withoutItem = dp[i - 1].find(mass);
        if (withoutItem == dp[i - 1].end() || withoutItem->second < dp[i].at(mass)) {
            chosen.push_back(i);
            mass -= input.masses[i - 1];
        }
    }
    std::reverse(chosen.begin(), chosen.end());
    printResult(best->first, input.massDecimals, chosen, Clock::now() - start);
}
