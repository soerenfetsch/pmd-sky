#include "main_game.h"
#include "common.h"
#include "debug.h"
#include "item.h"
#include "audio.h"
#include "dungeon.h"
#include "game_mode.h"
#include "dungeon_init.h"
#include "dungeon_init_2.h"
#include "script_variable.h"
#include "dungeon_util_static.h"
#include "dungeon_recruitment.h"
#include "dungeon_recruitment_2.h"
#include "item_util_4.h"
#include "directory_file.h"
#include "main_0200224C.h"
#include "main_0200330C.h"
#include "main_0200D81C.h"
#include "main_0200ECFC.h"
#include "main_0200F370.h"
#include "main_0200F874.h"
#include "main_02048BB4.h"
#include "main_02048CB8.h"
#include "main_0204E1E4.h"
#include "main_0204F050.h"
#include "main_0204F1F0.h"
#include "main_0204FB9C.h"
#include "main_0205B690.h"
#include "main_0205B77C.h"
#include "main_0205BBFC.h"

u32 ExplorersOfSkyMain(s32);
enum dungeon_id GetDungeonId(void);
s16 GetDungeonIdx(void);
s32 GetDungeonMode(void);
s32 GetDungeonObjective(void);
s32 GroundMainLoop(s32);
void LoadDungeonInitMain(struct dungeon_init*);
void LoadOverlay(s32);
void UnloadOverlay(s32);
s32 RunDungeonMode(struct dungeon_init* init, s32 arg1);
s8 sub_0204E7B8(void);
bool8 sub_0204F1B4(s8*);
s8 sub_02057CE8(void);
void sub_020582E0(u8 held_by);
void sub_020587C8(void);
s8 sub_0205BA70(s32);
void sub_0205F504(void);

extern struct bag_items *BAG_ITEMS_PTR_MIRROR;
extern struct team_member_table *TEAM_MEMBER_TABLE_PTR;
extern struct rescue_help *_020B0A5C;
extern const u8 ov10_022DC094[]; // "MainGame enter dungeon mode %d %d\n"
extern const u8 ov10_022DC0B8[]; // "dungeon fade out mode %d\n"
extern const u8 ov10_022DC0D4[]; // "dungeon getout result %d\n"

// Only really needed for matching
enum ground_start_mode {
    GROUND_START_MODE_6 = 6,
    GROUND_START_MODE_10 = 10,
};


bool8 MainGame(s32 arg0)
{
    s32 ground_result;
    bool8 return_val;
    struct item *bag_item;
    s32 item_idx;
    s32 pokemon_idx;
    s32 member_idx;
    s32 loss_idx;
    s32 script_var_val;
    struct dungeon_init dungeon_init;

    // Initial setup
    script_var_val = LoadScriptVariableValue(NULL, VAR_GROUND_START_MODE);
    return_val = FALSE;

    InitAudioCooldowns();
    FadeOutAllAudio(16);
    InitDungeonResult();

    if (arg0 == 0)
    {
        InitEventFlagScriptVars();
        script_var_val = 0;
    }
    else
    {
        if (script_var_val == 6)
        {
            if (arg0 == 2)
            {
                s32 temp_index = sub_0205BA70(7);
                // Using an enum here is necessary for matching
                enum ground_start_mode saved_mode = GROUND_START_MODE_10;
                SaveScriptVariableValue(NULL, VAR_GROUND_START_MODE, saved_mode);
                sub_0205B7C8((s8) temp_index);
                LoadOverlay(15);
                ExplorersOfSkyMain(9);
                UnloadOverlay(15);
                saved_mode = GROUND_START_MODE_6;
                SaveScriptVariableValue(NULL, VAR_GROUND_START_MODE, saved_mode);
                script_var_val = 7;
            }
            else if (arg0 == 3)
            {
                script_var_val = 10;
                SaveScriptVariableValue(NULL, VAR_GROUND_START_MODE, script_var_val);
                sub_0205B7C8(0);
                LoadOverlay(15);
                ExplorersOfSkyMain(10);
                UnloadOverlay(15);
            }
        }
        else if (script_var_val != 0 && script_var_val != 10)
        {
            script_var_val = 1;
        }
    }

    s32 next_mode = script_var_val;

    // Main loop
    while (TRUE)
    {
        script_var_val = next_mode;

        // This loads overlay 13, the personality quiz
        if (script_var_val == 15)
        {
            enum game_mode game_mode = GetGameMode();
            s32 dungeon_mode_special = GetDungeonModeSpecial(GetDungeonIdx());

            if ((game_mode != GAME_MODE_5) && (dungeon_mode_special != DMODE_OPEN_AND_REQUEST))
            {
                LoadOverlay(13);
                GroundMainLoop(15);
                UnloadOverlay(13);
            }

            next_mode = 16;
            continue;
        }

        if (script_var_val == 7)
        {
            ground_result = 0;
        }
        else if (script_var_val == 6)
        {
            ground_result = 2;
        }
        else
        {
            if (script_var_val == 10)
            {
                sub_020587C8();
                sub_02057CE8();
                CleanStickyItemsInBag();

                item_idx = 0;
                do
                {
                    bag_item = &BAG_ITEMS_PTR_MIRROR->bag_items->bag_items[item_idx];

                    if (ItemExists(bag_item->flags))
                    {
                        if (IsLosableItem(bag_item))
                        {
                            sub_020582E0(bag_item->held_by);
                            ItemZInit(bag_item);
                        }
                        else
                        {
                            RemoveHolderForItemInBag(bag_item);
                        }
                    }

                    ++item_idx;
                }
                while (item_idx < 50);

                RemoveEmptyItemsInBag();

                member_idx = 0;
                do
                {
                    struct team_member *member = &TEAM_MEMBER_TABLE_PTR->active_roster[member_idx];

                    if (GetFlag(member->flags, TEAM_MEMBER_FLAG_VALID)
                        && GetFlag(member->flags, TEAM_MEMBER_FLAG_UNK_1)
                        && ItemExists(member->held_item.flags))
                    {
                        ItemZInit(&member->held_item);
                    }

                    ++member_idx;
                }
                while (member_idx < 4);

                SetMoneyCarried(0);

                if (sub_0204AFD0())
                {
                    sub_0205F504();
                }
            }
            else if (script_var_val == 11)
            {
                struct dungeon_result dungeon_result;
                bool8 no_loss_penalty = FALSE;

                GetDungeonResult(&dungeon_result);

                if (GetGameMode() == GAME_MODE_NORMAL || GetGameMode() == GAME_MODE_SPECIAL_EPISODE)
                {
                    s16 dungeon_id = sub_0204F050();
                    s32 dungeon_mode = GetDungeonMode();

                    if (IsNoLossPenaltyDungeon(dungeon_id)
                        && dungeon_mode != DMODE_REQUEST
                        && dungeon_mode != DMODE_OPEN_AND_REQUEST)
                    {
                        no_loss_penalty = TRUE;
                    }
                }

                if (!no_loss_penalty
                    && (dungeon_result.dungeon_id < DUNGEON_NORMAL_FLY_MAZE
                        || dungeon_result.dungeon_id > DUNGEON_EXPLORER_MAZE)
                    && (s16)dungeon_result.end_reason.other != DAMAGE_SOURCE_ESCORT_FAINTED) // Faint reason
                {
                    loss_idx = 0;
                    do
                    {
                        if (ItemExists(BAG_ITEMS_PTR_MIRROR->bag_items->bag_items[loss_idx].flags))
                        {
                            if (BAG_ITEMS_PTR_MIRROR->bag_items->bag_items[loss_idx].id == ITEM_POKE)
                            {
                                sub_020582E0(BAG_ITEMS_PTR_MIRROR->bag_items->bag_items[loss_idx].held_by);
                                ItemZInit(&BAG_ITEMS_PTR_MIRROR->bag_items->bag_items[loss_idx]);
                            }
                            else
                            {
                                if (IsLosableItem((struct item *)BAG_ITEMS_PTR_MIRROR->bag_items->bag_items + loss_idx))
                                {
                                    // 50 percent chance to lose an item from the bag
                                    if ((s32)RandInt(100) < 50)
                                    {
                                        sub_020582E0(BAG_ITEMS_PTR_MIRROR->bag_items->bag_items[loss_idx].held_by);
                                        ItemZInit(&BAG_ITEMS_PTR_MIRROR->bag_items->bag_items[loss_idx]);
                                    }
                                }
                            }
                        }
                        ++loss_idx;
                    }
                    while (loss_idx < 50);

                    RemoveEmptyItemsInBag();
                    // Lose half the money
                    SetMoneyCarried((s32)GetMoneyCarried() / 2);
                }

                if (sub_0204AFD0())
                {
                    sub_0205F504();
                }
            }

            // Execute the ground main loop with overlay 13, the personality quiz, loaded
            LoadOverlay(13);
            ground_result = GroundMainLoop(script_var_val);
            UnloadOverlay(13);

            // Continue looping the ground main loop while result is 9
            if (ground_result == 9)
            {
                do
                {
                    LoadOverlay(13);
                    ground_result = GroundMainLoop(2);
                    UnloadOverlay(13);
                }
                while (ground_result == 9);
            }

            // Ground results 10 and 11 break the main loop
            
            if (ground_result == 10)
            {
                FadeOutAllAudio(16);
                return_val = TRUE;
                break;
            }

            if (ground_result == 11)
            {
                sub_02048C0C(1);
                FadeOutAllAudio(16);
                break;
            }

            // Ground result 4 executes the beginning of the main loop with script variable 15 followed by 16
            if (ground_result == 4)
            {
                next_mode = 15;
                continue;
            }
        }

        // Dungeon initialization
        MemZero((u8*)&dungeon_init, sizeof(struct dungeon_init));
        dungeon_init.show_rescues_left = 0;
        dungeon_init.has_guest_pokemon = 0;

        for (pokemon_idx = 0; pokemon_idx < 2; ++pokemon_idx)
        {
            struct ground_monster *guest_pokemon = &dungeon_init.guest_pokemon[pokemon_idx];
            MemsetSimple((u8*)guest_pokemon, 0, sizeof(struct ground_monster));
            dungeon_init.guest_pokemon[pokemon_idx].is_valid = FALSE;
            dungeon_init.guest_pokemon[pokemon_idx].id = 0;
        }

        // Determine dungeon entry method, ground result 5 should be the regular enter dungeon mode
        if (ground_result == 5)
        {
            sub_0204E7B8();
            LoadDungeonInitMain(&dungeon_init);
            // ov10_022DC094 is "MainGame enter dungeon mode %d %d\n"
            Debug_Print0(ov10_022DC094, dungeon_init.dungeon_objective, dungeon_init.dungeon_idx);
        }
        // Perhaps only set after quicksave or rescue as it skips the regular dungeon init initialization
        else if (ground_result == 0)
        {
            if (sub_02048CB8() == 0xF1207)
            {
                dungeon_init.show_rescues_left = TRUE;
                dungeon_init.field_0x4 = TRUE;
                dungeon_init.dungeon_objective = 0;

                if (_020B0A5C->monster.id == MONSTER_NONE)
                {
                    dungeon_init.has_guest_pokemon = FALSE;
                }
                else
                {
                    dungeon_init.has_guest_pokemon = TRUE;
                    sub_0205BBFC(&dungeon_init.guest_pokemon[0]);
                }

                // Determine whether a help item is provided by the friend rescue
                struct item help_item;
                sub_0205BC94(&help_item);

                if (help_item.id == ITEM_NOTHING)
                {
                    dungeon_init.send_help_item = FALSE;
                    ItemZInit(&dungeon_init.help_item);
                }
                else
                {
                    dungeon_init.send_help_item = TRUE;
                    dungeon_init.help_item = help_item;
                    dungeon_init.help_item.flags = ITEM_FLAG_EXISTS;
                }
            }
            else
            {
                ground_result = 1;
                script_var_val = 10;
            }

            MemsetSimple((u8*)(&_020B0A5C->monster), 0, sizeof(struct ground_monster));
            _020B0A5C->monster.id = MONSTER_NONE;
        }
        else if (ground_result == 2)
        {
            if (sub_02048BFC() == 2)
            {
                dungeon_init.field_0x4 = TRUE;
                dungeon_init.show_rescues_left = FALSE;

                if (sub_02048CB8() == 0xF1207)
                {
                    ground_result = 2;
                }
                else
                {
                    ground_result = 1;
                    script_var_val = 10;
                }
            }
            else
            {
                ground_result = 3;
            }

            if (ground_result == 3)
            {
                u8 dungeon_objective = GetDungeonObjective();
                ground_result = 1;
                script_var_val = 10;

                if (dungeon_objective <= 1)
                {
                    enum dungeon_id dg_id = GetDungeonId();

                    if (dg_id != 0xFF)
                    {
                        if (DoesNotSaveWhenEntering(dg_id))
                        {
                            if (sub_02048BFC() == 2)
                            {
                                ground_result = 3;
                                script_var_val = 6;
                            }
                        }
                        else
                        {
                            ground_result = 7;
                            script_var_val = 9;
                        }
                    }
                }
            }
            else if (ground_result == 1)
            {
                ground_result = 1;
                script_var_val = 10;
            }
        }

        // Check whether to enter dungeon mode after all
        if (ground_result == 5 ||
            ground_result == 0 ||
            ground_result == 2 ||
            ground_result == 3)
        {
            bool8 run_dungeon = TRUE;

            // Additional dungeon entry handling
            if (ground_result == 5)
            {
                s8 dungeon_enter_index;

                if (sub_0204F1B4(&dungeon_enter_index))
                {
                    struct unkStruct_020B0A54 *entry = (struct unkStruct_020B0A54 *)sub_0205B77C(dungeon_enter_index);
                    s32 value = (s8)entry->unkAC;

                    if (value > 1)
                    {
                        value--;
                    }
                    else
                    {
                        value = 0;
                    }

                    entry->unkAC = value;
                    LoadOverlay(15);
                    ExplorersOfSkyMain(8);
                    UnloadOverlay(15);
                }
                else if (!DoesNotSaveWhenEntering(GetDungeonId()))
                {
                    LoadOverlay(15);
                    ExplorersOfSkyMain(7);
                    UnloadOverlay(15);
                }

                if (Debug_GetDebugFlag(DEBUG_FLAG_GENERAL_DEBUG) != 0)
                {
                    LoadOverlay(15);
                    ground_result = ExplorersOfSkyMain(13);
                    UnloadOverlay(15);

                    run_dungeon = FALSE;

                    switch (ground_result)
                    {
                        case 3:
                            run_dungeon = TRUE;
                            break;
                        case 5:
                            dungeon_init.getout_result = 2;
                            break;
                        case 6:
                            dungeon_init.getout_result = 1;
                            break;
                        case 0:
                        case 1:
                        case 2:
                        case 4:
                        default:
                            dungeon_init.getout_result = -1;
                            break;
                    }

                    if (!run_dungeon)
                    {
                        CopyDefaultDungeonResult(&dungeon_init.result_summary);
                    }
                }
            }

            // Run the dungeon mode
            if (run_dungeon)
            {
                // ov10_022DC0B8 is "dungeon fade out mode %d\n"
                Debug_Print0(ov10_022DC0B8, dungeon_init.fade_out_mode);
                LoadOverlay(14);
                RunDungeonMode(&dungeon_init, 1);
                UnloadOverlay(14);
                sub_0204E8EC(NULL);
            }

            // ov10_022DC0D4 is "dungeon getout result %d\n"
            Debug_Print0(ov10_022DC0D4, dungeon_init.getout_result);

            if (dungeon_init.getout_result == 3)
            {
                return_val = TRUE;
                break;
            }
            else if (dungeon_init.getout_result == -2)
            {
                return_val = TRUE;
                break;
            }
            else
            {
                switch (dungeon_init.getout_result)
                {
                    case 1:
                        script_var_val = 8;
                        break;

                    case 4:
                        script_var_val = 8;
                        IncrementNbFriendRescues();
                        break;

                    case 2:
                        script_var_val = 9;
                        break;

                    case -1:
                        script_var_val = 11;
                        break;

                    case 5:
                        script_var_val = 10;
                        break;

                    default:
                        script_var_val = 10;
                        break;
                }
                
                // Store the dungeon result
                if (script_var_val == 8 || script_var_val == 9 || script_var_val == 11)
                {
                    SetDungeonResult(&dungeon_init.result_summary, TRUE);
                }
                else
                {
                    SetDungeonResult(NULL, FALSE);
                }
            }
        }

        next_mode = script_var_val;
        sub_0204E8EC(NULL);
    }

    return return_val;
}
