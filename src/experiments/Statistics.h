#pragma once

#include <vector>

/**
 * @brief Calculates the average of a list of values.
 *
 * @param values Values to average.
 * @return The average, or 0 if the list is empty.
 */
double mean(const std::vector<double>& values);

/**
 * @brief Calculates a win rate as a percentage.
 *
 * @param wins  Number of games won.
 * @param games Number of games played.
 * @return Win rate from 0 to 100, or 0 if no games were played.
 */
double winRatePercent(int wins, int games);
