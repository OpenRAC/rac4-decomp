#include "common.h"

typedef struct OverlayState {
    u8 dirty;
    u8 unknown1[7];
    s32 shown;
    s32 hidden;
} OverlayState;
typedef struct OverlayEntry {
    u32 tag;
    void (*show)(s32 context);
    void (*hide)(s32 context);
} OverlayEntry;
extern OverlayState D_00306D20[];
extern OverlayEntry D_003D8DE0[];

/* When a context is marked, runs the hide handler of every shown overlay not yet hidden. */
void func_0049A810(s32 context)
{
    OverlayState *state = (OverlayState *)((u32)D_00306D20 + (u32)context * sizeof(OverlayState));
    if (state->dirty) {
        s32 i = 0;
        OverlayEntry *entry = D_003D8DE0;
        state->dirty = 0;
        do {
            if (((state->shown >> i) & 1) && (((state->hidden >> i) ^ 1) & 1)) {
                if (entry->hide) {
                    entry->hide(context);
                }
            }
            i++;
            entry++;
        } while (i < 11);
        state->hidden = state->shown;
    }
}
