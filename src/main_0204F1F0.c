#include "main_0204F1F0.h"
#include "dungeon_init.h"

void SetDungeonResult(const struct dungeon_result *result, bool8 valid)
{
    if (result != NULL)
    {
        DUNGEON_RESULT = *result;
        _022AB4F8[1] = valid;
    }
    else
    {
        _022AB4F8[1] = FALSE;
    }
}

bool8 GetDungeonResult(struct dungeon_result *result)
{
    if (result != NULL)
    {
        *result = DUNGEON_RESULT;
    }

    return _022AB4F8[1];
}
