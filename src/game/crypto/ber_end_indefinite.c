#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
/* Ported from rac3-decomp's func_L39_00510B58 (src/levels/39_multiplayer_menu/L39_005103A0.c, GPL-3.0), the same code in both games. */

extern u8 ber_end_of_contents_bytes[];
typedef struct S_00510B58_Obj S_00510B58_Obj;
typedef struct {
    s32 (*fn0)(S_00510B58_Obj *, u8 *, s32);
} S_00510B58_Vt;
struct S_00510B58_Obj {
    S_00510B58_Vt *vt;
    s32 indefinite;
    s32 pad[5];
    S_00510B58_Obj *sink;
};
/* If an indefinite length element is open, clears the flag and writes the two end of contents
   bytes to the sink. */
s32 ber_end_indefinite(S_00510B58_Obj *ctx) {
    if (ctx->indefinite != 1) {
        return 0;
    }
    ctx->indefinite = 0;
    ctx = ctx->sink;
    return ctx->vt->fn0(ctx, ber_end_of_contents_bytes, 2);
}
