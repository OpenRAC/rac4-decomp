/* PAL version of func_L00_006B82D0: frame counts for 50 Hz. */
#include "common.h"

/* Tail shape (dead else-if arm) follows rac3-decomp func_L39_0062BF58. */
typedef struct {
    u8 *handle[2];
} HandlePair;

typedef struct {
    u8 pad0[0x644];
    s32 f644;
    u8 pad648[8];
    s32 f650;
    u8 pad654[0x7E0 - 0x654];
    u8 *f7E0[2];
    HandlePair f7E8;
    u8 pad7F0[4];
    s32 f7F4;
    u8 pad7F8[4];
    s32 f7FC;
    s32 f800[2];
    u8 pad808[0x2318 - 0x808];
    s32 f2318;
    u8 pad231C[0x25CC - 0x231C];
    s32 f25CC;
    u8 pad25D0[0x268C - 0x25D0];
    s32 f268C;
    u8 pad2690[0x2E20 - 0x2690];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    u8 *f2EF0;
} Type1;

extern s32 func_L00_006BB8B0(void *, s32, s32);
extern void func_0046FB00(void *, void *, s32);
extern void func_00513728(void *, s32);
extern s32 func_L00_006B6F88(const u8 *owner, s32 selector, f32 *output);
extern void func_L00_006B8148(void *, s32, s32, s32, s32, s32);
extern s32 D_L00_002206C8[2];

/* Validate two object handles, recreating stale ones and updating their properties. */
void func_L00_006BBBB0(Type1 *p) {
    s32 slot;
    for (slot = 0; slot < 2; slot++) {
        s32 made = 0;
        f32 out;
        s32 ready = func_L00_006BB8B0(p, slot, p->f2EF0[0x54]);
        s32 bits = ready & 0x40;
        s32 alt = bits != 0;
        u8 *h;
        HandlePair *other;

        if (ready != 0 && p->f2318 != p->f7FC) {
            if (p->f7E0[slot] != 0) {
                if (p->f25CC == 0x7D) {
                    if (p->f268C == 2) goto kept;
                    func_0046FB00(p->f2EF0, p->f7E0[slot], 1);
                } else {
                    func_0046FB00(p->f2EF0, p->f7E0[slot], 6);
                }
                p->f7E0[slot] = 0;
            kept:;
            }
            func_L00_006B8148(p, slot, alt, p->f2EF0[0x54], 0,
                              p->f650 < 0 ? p->f644 : D_L00_002206C8[p->f650]);
        } else if (ready != 0 && p->f7E0[slot] == 0 && p->f7E8.handle[slot] == 0) {
            made = 1;
            if (ready & 0x20) {
                func_L00_006B8148(p, slot, alt, 0, 0, 0x11);
            } else {
                func_L00_006B8148(p, slot, alt, p->f2EF0[0x54], 0,
                                  p->f650 < 0 ? p->f644 : D_L00_002206C8[p->f650]);
            }
        } else if (ready == 0) {
            if (p->f7E0[slot] != 0) {
                if (p->f2318 == 5) {
                    func_0046FB00(p->f2EF0, p->f7E0[slot], 7);
                }
                if (p->f2318 == 15) {
                    func_0046FB00(p->f2EF0, p->f7E0[slot], 7);
                } else {
                    func_0046FB00(p->f2EF0, p->f7E0[slot], 0x19);
                }
                p->f7E0[slot] = 0;
            } else {
                continue;
            }
        }
        h = p->f7E0[slot];
        if (h != 0) {
            u32 a54 = p->f2EF0[0x54];
            u32 b54;
            if (a54 >= 5) func_00513728(p, 0);
            if (p->f800[slot] != 0 || p->f7E0[slot][0x16] == 0 || p->f7E0[slot][0x16] == 0xFF) {
                p->f800[slot] = 0;
                func_0046FB00(p->f2EF0, p->f7E0[slot], 8);
                p->f7E0[slot] = 0;
                func_L00_006B8148(p, slot, alt, p->f2EF0[0x54], 0, 8);
            }
            other = &p->f7E8;
            if (other->handle[slot] != 0 || p->f7F4 != 0) {
                if (p->f7E0[slot] != 0) {
                    func_0046FB00(p->f2EF0, p->f7E0[slot], 6);
                    p->f7E0[slot] = 0;
                }
            } else if ((b54 = p->f2EF0[0x54]) == 0x73 || p->f2E20 <= 0.0f) {
                if (p->f7E0[slot] != 0) {
                    func_0046FB00(p->f2EF0, p->f7E0[slot], 6);
                    p->f7E0[slot] = 0;
                }
            }
            func_L00_006B6F88((u8 *)p, p->f2EF0[0x54], &out);
            if (!made) {
                u16 anim = p->f2EF0[0x54];
                s32 i;
                s32 t;
                s32 cur = h[0x14];
                if (cur != 0xFF) {
                    for (i = 0; i < 2; i++) { t = p->f2EF0[0x54]; h[0x14] = t; }
                    cur = t;
                } else if (h[0x14] != anim && anim != 0 && ready != 0) {
                    made = 1; alt = 0;
                }
                if (cur != 0xFF) {
                    *(s32 *)(h + 8) = 0;
                    *(s16 *)(h + 0xC) = p->f644;
                }
            }
        }
    }
}
