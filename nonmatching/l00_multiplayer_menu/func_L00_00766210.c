/*
 * SIZE ours 176 / disc 196. The sparse status dispatch and payload copy schedule differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00766210 nonmatching/l00_multiplayer_menu/func_L00_00766210.c --diff
 */
#include "common.h"

typedef struct { u32 words[6]; s32 status; } Reply;
extern u8 *D_002233A4;
extern s32 D_00172194;

/* Records an unsuccessful reply and copies its payload into the menu state. */
void func_L00_00766210(Reply *reply) {
    u8 *session = D_002233A4;
    u8 *state = *(u8 **)(session + 0x34);
    if (session[0x1D] == 0) {
        s32 status = reply->status;
        switch (status) {
        case -0x3DF:
        case -0x3DD:
        case -0x3DC:
        case -0x3DB:
            break;
        case 0:
            goto done;
        default:
            if (status >= 0) {
                goto done;
            }
            break;
        }
        *(s32 *)(session + 0x10) = 1;
        if (*(s32 *)(session + 0x14) == 0) {
            *(s32 *)(session + 0x14) = 1;
        }
    }
done:
    *(s32 *)state = -1;
    D_00172194 = -1;
    *(Reply *)(state + 0x114) = *reply;
    state[0x2D] = 0;
}
