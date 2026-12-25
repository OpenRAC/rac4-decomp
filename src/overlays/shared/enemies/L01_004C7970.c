#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x6A];
    u16 clock;
};
/* Update the observed field through the documented pointer offsets. */

/* Advances the moby's 16-bit clock at +0x6A by one. */
void func_L01_004C7970(Type1 *moby) {
    moby->clock = (u16) (moby->clock + 1);
}
