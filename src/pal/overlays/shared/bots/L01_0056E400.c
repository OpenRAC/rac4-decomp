#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s16 id;
    u8 pad02[0x22];
} StateSlot;

extern s32 func_L01_0056E200__pal(const void *state, s32 index);
extern s32 func_L01_0056B6E0(void *state, s32 index);
extern s32 text_id_remap(s32 classId);
extern s32 func_L01_00588C68(s32 classId);

/* Check for a live object associated with a pending, enabled slot. */
s32 func_L01_0056E400(void *state)
{
    const StateSlot *slot = (const StateSlot *)((u8 *)state + 0x50);
    s32 index = 0;

    do {
        if (func_L01_0056E200__pal(state, index) != 0) {
            index++;
            goto advance_slot;
        }
        if (func_L01_0056B6E0(state, index) == 0) {
            index++;
            goto advance_slot;
        }
        if (slot->id == 0x253B) {
            if (func_L01_00588C68(0x99C) != 0)
                return 1;
            index++;
            goto advance_slot;
        }
        if (func_L01_00588C68(text_id_remap(slot->id)) != 0)
            return 1;
        index++;
advance_slot:
        slot++;
    } while (index < 8);
    return 0;
}
