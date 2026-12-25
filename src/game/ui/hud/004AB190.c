#include "common.h"
#include "names/game.h"

extern s32 gui_context_current(void);

typedef struct {
    s16 f0;
    u8 pad2[0x12];
    s32 f14;
    u8 pad18[4];
} Rec28;

typedef struct {
    u8 pad0[0x158];
    s32 f158;
    s32 f15C;
    s32 (*f160)(s32, s32, s32);
    s32 f164;
    s32 f168;
    u8 pad16C[4];
} Rec368;

extern Rec28 D_308460[];
extern Rec368 D_308B80[];

/* Returns whether a map mark can be selected: its kind matches the current selection and the
   filter callback, if any, accepts it. */
s32 func_004AB190(s32 mark) {
    s32 (*filter)(s32, s32, s32);
    s32 player;

    player = gui_context_current();
    if ((mark < 0) || (D_308460[mark].f0 != D_308B80[player].f158)) {
        return 0;
    }
    filter = D_308B80[player].f160;
    return (filter != 0) ? filter(player, D_308460[mark].f14, D_308B80[player].f168) : 1;
}
