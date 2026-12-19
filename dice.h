#ifndef DICE_H_
#define DICE_H_

#include <vector>

struct DiceGroup {
  int count;
  int sides;
  int modifier = 0;
};

int dice(const std::vector<DiceGroup>& groups);

#endif  // DICE_H_
