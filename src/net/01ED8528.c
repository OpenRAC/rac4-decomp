/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    u32 f0C;
    u16 f10;
} Unk1ED8528;

u32 func_01ED8528(Unk1ED8528 *a0) {
    u16 a1;
    u32 a2;
    if (a0 == NULL) {
        return 0xFFFF;
    }
    a1 = a0->f10;
    a2 = a0->f0C;
    while (a1 < 0x20) {
        u32 v1 = a2 >> a1;
        if (v1 & 1) {
            a0->f10 = a1;
            return a1;
        }
        if (v1 == 0) {
            return 0xFFFF;
        }
        a1++;
    }
    a0->f10 = -1;
    return 0xFFFF;
}
