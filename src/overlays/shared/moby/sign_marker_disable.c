#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f00[0xBE];
    u8 state_flags;
} MobyView;

extern void func_00591BD8(MobyView *o, u8 state, s32 type);

/* Clear bit 2 (0x04) of the object's +0xBE flag byte, then set its state to 1 with type -1. */
void sign_marker_disable(MobyView *o) {
    o->state_flags = o->state_flags & 0xFB;
    func_00591BD8(o, 1, -1);
}
