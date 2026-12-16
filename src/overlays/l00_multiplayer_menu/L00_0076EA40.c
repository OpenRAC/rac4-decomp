/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad[0x10];
    s32 f10;
    s32 f14;
} Unk76EA40;

extern s32 D_00172798[];
extern Unk76EA40 *D_002233A4;
void func_L00_0076F280(void *);

s32 func_L00_0076EA40(void *arg) {
    Unk76EA40 *p = D_002233A4;
    s32 mode = D_00172798[0];
    s32 ret = 1;
    s32 val;
    if (mode == 5) {
        val = 0x3B;
    } else if (mode == 2) {
        val = 0x3C;
    } else if (mode == 4) {
        val = 0x3D;
    } else if (mode == 6) {
        val = 0x3E;
    } else if (mode == 7) {
        val = 0x33;
    } else {
        goto other;
    }
    /* Weight the shared state accesses for EE-GCC (docs/agents/levers.md). */
    do {
        do {
            do {
                p->f10 = val;
                if (p->f14 == 0) {
                    p->f14 = val;
                }
            } while (0);
        } while (0);
    } while (0);
    func_L00_0076F280(arg);
    ret = 0;
    goto done;
other:
    if (mode == 3) ret = 0;
done:
    return ret;
}
