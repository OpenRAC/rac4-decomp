#include "common.h"

typedef struct {
    u8 pad[0x25CC];
    s32 state;
} Hero;

/* Whether the word at +0x25CC is 0x31 or 0x98. */
s32 func_L00_006F3930(Hero *o) {
    s32 k = o->state;
    if (k == 0x31 || k == 0x98) {
        return 1;
    }
    return 0;
}
