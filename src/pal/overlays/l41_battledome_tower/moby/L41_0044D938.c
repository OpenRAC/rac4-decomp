#include "common.h"
#include "names/pal/game.h"
typedef struct {
    u8 pad[8];
    s32 (*get)(u8 *);
    u8 gap[12];
    void (*apply)(u8 *);
} Methods;
extern Methods *class_vtable_get(s32, s32, s32);
extern u8 *D_L41_00379F60[];
/* Destroys every listed moby of class 0x2628 for which the class filter result differs from the
   argument (-1 destroys all). */
void func_L41_0044D938(s32 id) {
    Methods *m = class_vtable_get(0x2628, 0, 32);
    s32 i;
    if (m && m->get) {
        for (i = 0; i < 64; i++) {
            u8 *p = D_L41_00379F60[i];
            if (!p)
                continue;
            if ((*(u64 *)(p + 0x30) & ((u64)0x8208 << 29)) == ((u64)0x8200 << 23) && !*(s32 *)(p + 0x98))
                continue;
            if (*(s16 *)(p + 0xBC) != 0x2628)
                continue;
            if (id == -1 || m->get(p) != id)
                m->apply(p);
        }
    }
}
