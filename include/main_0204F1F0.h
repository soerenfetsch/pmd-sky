#ifndef PMDSKY_MAIN_0204F1F0_H
#define PMDSKY_MAIN_0204F1F0_H

#include "util.h"

struct dungeon_result;

void SetDungeonResult(const struct dungeon_result *result, bool8 valid);
// Copies the stored result if requested, even when the return value is FALSE.
bool8 GetDungeonResult(struct dungeon_result *result);

#endif //PMDSKY_MAIN_0204F1F0_H
