/*
 * SIZE ours 412 / disc 424. Error dispatch, alignment-sensitive structure copy and register allocation differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00766068 nonmatching/l00_multiplayer_menu/func_L00_00766068.c --diff
 */
#include "common.h"

typedef struct { u32 words[49]; } Reply;
extern u8 *D_002233A4;
extern u8 D_172160[];

/* Saves the reply and clears the pending-state flags. */
void func_L00_00766068(Reply *reply) {
    u8 *session = D_002233A4;
    u8 *state = *(u8 **)(session + 0x34);
    if (session[0x1D] == 0) {
        s32 error = 0;
        switch ((s32)reply->words[6]) {
        case -0x3E6: error = 15; break;
        case -0x3E5: error = 16; break;
        case -0x3DF:
        case -0x3DD:
        case -0x3DC:
        case -0x3DB: error = 1; break;
        case -0x3D2: error = 10; break;
        case 0: {
            s32 wait;
            for (wait = 1; wait >= 0; wait--) {
            }
            break;
        }
        }
        if (error != 0) {
            *(s32 *)(session + 0x10) = error;
            if (*(s32 *)(session + 0x14) == 0) {
                *(s32 *)(session + 0x14) = error;
            }
        }
        *(s32 *)(state + 0x24) = 0;
        *(s32 *)(D_172160 + 0x11C) = 0;
        state[0x28] = 0;
        D_172160[0x120] = 0;
        *(Reply *)(state + 0x50) = *reply;
        state[0x2C] = 0;
    }
}
