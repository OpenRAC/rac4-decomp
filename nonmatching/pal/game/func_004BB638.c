/* cflags: -Wuninitialized */
/* Not matching yet. BYTES 1/100 (1 words differ).
 * Differing instruction offsets include 0x44.
 * Reproduce with
 * python tools/check_func.py --version pal func_004BB638 nonmatching/pal/game/func_004BB638.c --diff
 */
#include "common.h"

typedef struct {
    s32 field00;
    s32 index;
    u8 remaining[12];
} CursorContext;

typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 itemA;
    s32 itemB;
    s32 itemC;
    void (*action)(s32 direction);
} CursorAction;

extern CursorContext D_0030A490[];
extern const CursorAction D_003D95A0[];
extern s32 func_00506BB8(void);

void func_004BB638(s32 decrement)
{
    s32 slot = func_00506BB8();
    const CursorAction *action = D_003D95A0;
    const CursorContext *context = D_0030A490;
    u32 direction = 0xFFFFFFFFu;
    s32 selection;

    selection = context[slot].index;

    if (decrement == 0) {
        direction = 1;
    }
    action = &action[selection];
    action->action((s32)direction);
}
