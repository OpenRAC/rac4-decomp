/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad00[0x74];
    s16 f74;
} Unk4D5BD0;

void func_004D5BD0(Unk4D5BD0 *a0, Unk4D5BD0 *a1, u32 a2) {
    if (a2 < 3) {
        a0->f74 = 0;
        a1->f74 = 1 << a2;
    }
}
