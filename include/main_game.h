#ifndef PMDSKY_MAIN_GAME_H
#define PMDSKY_MAIN_GAME_H

#include "util.h"
#include "common.h"
#include "item.h"

struct rescue_help {
    // 0x0
    struct ground_monster monster;
    // 0x44
    struct item item;
}; // Size: 0x4C

bool8 MainGame(s32 arg0);

#endif //PMDSKY_MAIN_GAME_H
