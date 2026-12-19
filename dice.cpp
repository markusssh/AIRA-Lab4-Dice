#include "dice.h"

#include <random>

int dice(const std::vector<DiceGroup>& groups) {
  static std::mt19937 generator(std::random_device{}());
  int total = 0;
  for (const DiceGroup& group : groups) {
    std::uniform_int_distribution<int> side(1, group.sides);
    for (int i = 0; i < group.count; ++i) {
      total += side(generator);
    }
    total += group.modifier;
  }
  return total;
}
