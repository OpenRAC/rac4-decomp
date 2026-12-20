#include "vu0.h"
#include "pal/player_slots.h"

typedef struct {
    u8 active;
    u8 pad01[3];
    s32 transformIndex;
    u8 pad08[0x38];
    vu0_q saved[2];
} StationState;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 opacity;
    u8 pad31[0xAC - 0x31];
    StationState *data;
    u8 padB0[0xBE - 0xB0];
    u8 flags;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rotation;
} StationObject;

extern s32 D_0021EC58, D_0021DE98;
extern s32 D_00269A40[];
extern u8 D_0021EC70, D_00220C10, D_00220C11;
extern u8 D_001F8878[];
extern u8 *D_00222EA0;

extern void func_00474368(StationObject *, s32, s32);
extern void func_00520F80(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void func_L00_005D1D58(s32, s32);

/* Progress rows hold 64 twelve-byte entries followed by a four-byte tail at +0x300. */
enum { ENTRY_SIZE = 12, ROW_FLAGS = 64 * ENTRY_SIZE, ROW_SIZE = ROW_FLAGS + 4 };

static inline u8 *currentEntry(void)
{
    return D_0021EC58 * ENTRY_SIZE + ((D_0021DE98 - 1) % 20) * ROW_SIZE + D_001F8878;
}

s32 func_L01_00513AD8(StationObject *obj)
{
    StationState *data;
    u8 *transform, *player;
    s32 i, handled = 1;

    if (D_0021EC58 >= 8 && !D_0021EC70)
        return 1;
    if (obj->state)
        return 0;

    data = obj->data;
    obj->opacity = 255;
    {
        vu0_q *saved = data->saved;
        saved[0] = obj->position;
        saved[1] = obj->rotation;
    }

    if (D_0021EC58 == 1 || D_0021EC58 == 6) {
        u8 *record = currentEntry();
        if (!record[9])
            record[9] = 1;
    }

    if (D_00220C10 && D_00220C11) {
        u8 *entry;
        func_00474368(obj, 6, 1);
        entry = currentEntry();
        if (!entry[9])
            entry[9] = handled;
        return handled;
    } else if (data->active) {
        func_00474368(obj, 8, 0);
        if ((obj->flags ^ 1) & 1)
            obj->flags |= 1;
    } else if (D_00220C10 && !D_00220C11) {
        s32 flags = D_001F8878[((D_0021DE98 - 1) % 20) * ROW_SIZE + ROW_FLAGS];
        if ((flags >> 4) & 1) {
            transform = D_00222EA0 + 0x80 * data->transformIndex;
            /* The shared slot storage permits the final read-ahead.
             * Only slots 0 through 9 are processed. */
            for (i = 0, player = D_003660F8[0]; i < PAL_PLAYER_SLOT_COUNT;
                 player = D_003660F8[++i]) {
                if (player)
                    func_00520F80(player, transform + 0x30, transform + 0x70, -1, 1, 1, 0, 1);
            }
            func_L00_005D1D58(0, 0);
            if (D_00269A40[0])
                return 1;
            func_00474368(obj, 12, 1);
        } else {
            func_00474368(obj, 13, 1);
        }
    } else {
        func_00474368(obj, 1, 1);
    }
    return 1;
}
