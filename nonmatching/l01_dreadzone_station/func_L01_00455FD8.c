/* NTSC-U: SIZE ours 424 / disc 436.
 * The mode gates and pool loops differ in branch and relocation placement.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00455FD8 nonmatching/l01_dreadzone_station/func_L01_00455FD8.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x120];
    vu0_q f120;
    u8 pad130[0x28A];
    s16 f3BA;
    u8 pad3BC[0x2B44];
    u8 *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
} Type1;

typedef struct {
    u8 pad0[0x3E];
    u8 f3E;
    u8 pad3F[9];
    Type1 *f48;
    u8 *f4C;
} Type2;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x8B];
    Type2 *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[0x42];
} Type3;

extern s32 D_0021DE10;
extern s32 D_0021EBD8;
extern s32 D_0021DDB4;
extern s32 D_0021E814;
extern Type3 *D_00222D14;
extern Type3 *D_00222D2C;
extern Type1 *D_003660F8[];
extern s32 D_001711D0[];
extern void func_0048FA80(void *);
extern void func_00453608(void *, s32, s32);
extern void func_L01_005D72F8(s32, s32);

/* Restores a saved buffer to each eligible object in the pool. */
void func_L01_00455FD8(void)
{
    Type3 *obj;
    Type2 *state;
    Type1 *owner;
    Type1 **slot;
    Type1 *player;
    s32 i;

    if (D_0021DE10 != 1 && D_0021DE10 != 0x15) {
        return;
    }
    if (D_0021EBD8 != 8 && D_0021DDB4 != 2 && D_0021DDB4 != 1 &&
        D_0021E814 != 2 && D_0021E814 != 1) {
        return;
    }
    for (obj = D_00222D14; obj < D_00222D2C; ++obj) {
        if (obj->fBC != 0x2120) {
            continue;
        }
        state = obj->fAC;
        owner = state->f48;
        if (owner == NULL || state->f4C == NULL || obj->f20 >= 0xE) {
            continue;
        }
        owner->f2F00 = state->f4C;
        state->f4C = NULL;
        func_0048FA80(state->f48->f2F00);
        func_00453608(state->f48->f2F00 + 0x354, 0, 0x1C);
        state->f48->f120 = 0;
        slot = D_003660F8;
        player = *slot;
        i = 9;
        do {
            if (player != NULL) {
                player->f3BA = 30;
                func_L01_005D72F8(player->f2F10, 30);
            }
            ++slot;
            --i;
            player = *slot;
        } while (i >= 0);
        D_001711D0[state->f48->f2F10] = state->f3E;
    }
}
