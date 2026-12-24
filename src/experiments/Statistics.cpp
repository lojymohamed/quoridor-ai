#include "experiments/Statistics.h"

#include <algorithm>
#include <numeric>

double mean(const std::vector<double>& values) {
    if (values.empty()) {
        return 0.0;
    }
    return std::accumulate(values.begin(), values.end(), 0.0)
        / static_cast<double>(values.size());
}

double winRatePercent(int wins, int games) {
    if (games <= 0) {
        return 0.0;
    }
    const int clampedWins = std::clamp(wins, 0, games);
    return 100.0 * static_cast<double>(clampedWins)
        / static_cast<double>(games);
}
