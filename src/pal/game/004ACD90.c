#include "common.h"

typedef struct {
    s16 id;
    u8 pad2[0x12];
    s32 unk14;
    s32 timer;
} Slot;

typedef struct {
    u8 pad0[0x148];
    s32 unk148;
    s32 flags;
    u8 pad150[0x20];
} Player;

extern Slot D_00308560[64];
extern Player D_00308C80[];

extern s32 func_00505B20(void);
extern s32 func_00506000(s32 handle, s32 enabled);
extern void func_004ACF50(s32 slot, s32 row);

/* Lists the used slots of D_00308560 by id, from id 0x13 down to 0 (the player's own slot last within an id),
 * one row each through func_004ACF50, then hides the rows left over up to 64. */
void func_004ACD90(void)
{
    s32 ctx = func_00505B20();
    Player *player = &D_00308C80[ctx];
    s32 count = 0x3F;
    s32 mask = 0;
    s32 row;
    s32 id;
    s32 i;
    s32 j;

    func_00506000(0x7000E, 0);
    while (count > 0 && D_00308560[count - 1].id == -1) {
        count--;
    }
    for (j = 0; j < count; j++) {
        if (D_00308560[j].id != -1) {
            mask |= 1 << D_00308560[j].id;
        }
    }
    row = 0;
    for (id = 0x13; id >= 0; id--) {
        if ((mask >> id) & 1) {
            s32 own = 0;

            for (i = 0; i < count; i++) {
                if (D_00308560[i].id == id) {
                    if (i == player->unk148) {
                        own = 1;
                    } else {
                        func_004ACF50(i, row);
                        row++;
                    }
                }
            }
            if (own) {
                func_004ACF50(player->unk148, row++);
            }
        }
    }
    for (; row < 0x40; row++) {
        func_00506000(0x70010 + row * 8, 0);
    }
}
