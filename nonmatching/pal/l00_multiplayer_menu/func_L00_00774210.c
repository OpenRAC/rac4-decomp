/* SCES_532.85 near miss.
 * SIZE 124/128. The compiler shares the +0x14 field load across status-code branches.
 * The two calls move in the candidate. Their retail targets decode to
 * 0x00161128 and 0x00161340 in the L00 PAL placement.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L00_00774210 nonmatching/pal/l00_multiplayer_menu/func_L00_00774210.c --diff
 */
#include "pal/global_002234A4.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x30];
    u8 *f48;
} Context;

typedef struct {
    u8 pad00[0x18];
    s32 status;
    s32 id;
} Response;

extern void func_00161128(s32 id);
extern void func_00161340(s32 status);

void func_L00_00774210(const Response *response)
{
    Context *context = D_002234A4;
    u8 *state = context->f48;
    s32 status = response->status;
    s32 code;

    if (status != 0) {
        if (status == -0x3CF) {
            code = 0x35;
        } else if (status == -0x3C7) {
            code = 3;
        } else {
            code = 0x34;
        }
        context->f10 = code;
        if (context->f14 == 0) {
            context->f14 = code;
        }
    } else {
        func_00161128(response->id);
        func_00161340(1);
    }
    state[1] = 0;
}
