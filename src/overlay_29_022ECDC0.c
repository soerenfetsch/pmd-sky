#include "dungeon.h"
#include "dungeon_mode.h"
#include "main_0202593C.h"
#include "overlay_29_022ECDC0.h"
#include "dungeon_util_static.h"
#include "overlay_29_023000E4.h"

extern char *strcpy(char *dest, const char *src);
extern void *memset(void *s, s32 c, u32 n);
extern void CreateMonsterSummaryFromMonster(struct monster_summary *dest, struct entity *target);

extern struct dungeon *DUNGEON_PTR;
extern char FAINT_CAUSE_NAME_BUFFER[40];

void ov29_022ECD84(struct entity *entity)
{
    if (!EntityIsValid__022ECDC0(entity))
        return;
    if (entity->type != ENTITY_MONSTER)
        return;
    if (entity->info == 0)
        return;
    GetMonsterName(FAINT_CAUSE_NAME_BUFFER, (struct monster *)entity->info);
}

bool8 EntityIsValid__022ECDC0(struct entity *entity)
{
    if (entity == NULL)
        return FALSE;

    return GetEntityType(entity) != ENTITY_NOTHING;
}

void CreateDungeonResult(s32 reason, struct entity *source, struct entity *target, const u8 *other_name)
{
    struct dungeon_result *result_summary = &DUNGEON_PTR->result;
    struct monster *source_info = NULL;

    if (EntityIsValid__022ECDC0(source))
    {
        if (source->type == ENTITY_MONSTER)
            source_info = source->info;
    }

    struct monster *target_info = target->info;

    if (source_info != NULL)
    {
        GetMonsterName(result_summary->cause_name, source_info);
    }
    else if (((u8 *)FAINT_CAUSE_NAME_BUFFER)[0] != '\0')
    {
        strcpy(result_summary->cause_name, FAINT_CAUSE_NAME_BUFFER);
    }
    else
    {
#ifdef JAPAN
        GetStringFromFileVeneer((u8 *)result_summary->cause_name, 0x889);
#else
        GetStringFromFileVeneer((u8 *)result_summary->cause_name, 0xA41);
#endif
    }

    GetMonsterName(result_summary->target_name, target_info);

    if (other_name == NULL)
    {
        result_summary->other_monster_name[0] = '\0';
    }
    else
    {
        strcpy(result_summary->other_monster_name, (const char *)other_name);
    }

    CreateMonsterSummaryFromMonster(&result_summary->getout_monster_summary, target);

    result_summary->end_reason.other = (enum damage_source_non_move)reason;
    result_summary->held_item = target_info->held_item;
    result_summary->exp = target_info->exp;
    result_summary->level = target_info->level;
    s32 target_hp = target_info->max_hp_stat + target_info->max_hp_boost;
    result_summary->max_hp = target_hp > MAX_HP_LIMIT ? MAX_HP_LIMIT : target_hp;
    result_summary->offensive_stats[0] = target_info->offensive_stats[0];
    result_summary->offensive_stats[1] = target_info->offensive_stats[1];
    result_summary->defensive_stats[0] = target_info->defensive_stats[0];
    result_summary->defensive_stats[1] = target_info->defensive_stats[1];
    struct dungeon *dungeon = DUNGEON_PTR;
    result_summary->dungeon_id = dungeon->id;
    result_summary->floor = dungeon->floor;

    memset(FAINT_CAUSE_NAME_BUFFER, 0, sizeof(FAINT_CAUSE_NAME_BUFFER));
}
