#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "dice.h"

constexpr int kRolls = 1000000;
constexpr int kBarWidth = 50;

void printDistribution(const std::string& name,
                       const std::vector<DiceGroup>& groups) {
  int min = 0;
  int max = 0;
  for (const DiceGroup& group : groups) {
    min += group.count + group.modifier;
    max += group.count * group.sides + group.modifier;
  }

  std::vector<int> counts(max - min + 1, 0);
  for (int i = 0; i < kRolls; ++i) {
    ++counts[dice(groups) - min];
  }

  int max_count = 0;
  for (int count : counts) {
    if (count > max_count) {
      max_count = count;
    }
  }

  std::cout << name << " (" << kRolls << " rolls)\n";
  for (int sum = min; sum <= max; ++sum) {
    int count = counts[sum - min];
    double percent = 100.0 * count / kRolls;
    int bar = count * kBarWidth / max_count;
    std::cout << std::setw(3) << sum << ' ' << std::fixed
              << std::setprecision(2) << std::setw(5) << percent << "% "
              << std::string(bar, '#') << '\n';
  }
  std::cout << '\n';
}

int main() {
  std::cout << "2d6+2,3d10: " << dice({{2, 6, 2}, {3, 10}}) << "\n\n";

  printDistribution("1d6", {{1, 6}});
  printDistribution("2d6", {{2, 6}});
  printDistribution("3d6", {{3, 6}});
  printDistribution("1d10", {{1, 10}});
  printDistribution("2d10", {{2, 10}});
  printDistribution("3d10", {{3, 10}});
  return 0;
}
