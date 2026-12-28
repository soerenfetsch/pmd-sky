#ifndef PMDSKY_MAIN_GAME_H
#define PMDSKY_MAIN_GAME_H

#include "util.h"
#include "common.h"
#include "item.h"
#include "dungeon_mode.h"

struct dungeon_result {
    // 0x0
    char cause_entity_name[10];
    // 0xA: Unknown
    u8 field_0xA[0x50];
    // 0x5A: Reason why the dungeon ended
    union damage_source end_reason;
    // 0x5C: Dungeon ID, possibly struct with floor
    enum dungeon_id dungeon_id;
    // 0x5D
    u8 floor;
    // 0x5E: Item held by the target monster
    struct item held_item;
    // 0x64
    s32 exp;
    // 0x68
    s16 max_hp;
    // 0x6A
    u8 offensive_stats[2];
    // 0x6C
    u8 defensive_stats[2];
    // 0x6E
    u8 level;
    // 0x6F
    u8 field_0x6F;
    // 0x70
    struct monster_summary summary;
}; // Size: 0xE8

struct rescue_help {
    // 0x0
    struct ground_monster monster;
    // 0x44
    struct item item;
}; // Size: 0x4C

bool8 MainGame(s32 arg0);

#endif //PMDSKY_MAIN_GAME_H
