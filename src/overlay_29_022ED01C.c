#include "overlay_29_022ED01C.h"
#include "dungeon.h"
#include "main_0200330C.h"

extern struct dungeon *DUNGEON_PTR;

void CopyDungeonResult(struct dungeon_result *dest)
{
    if (DUNGEON_PTR != NULL)
        *dest = DUNGEON_PTR->result;
    else
        MemZero((u8*)dest, sizeof(struct dungeon_result));
}

void SetForcedLossReason(enum forced_loss_reason reason)
{
    DUNGEON_PTR->forced_loss_reason = reason;
}

enum forced_loss_reason GetForcedLossReason(void)
{
    return DUNGEON_PTR->forced_loss_reason;
}
