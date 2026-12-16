/* cflags: -mvu0-use-vf0-vf3 */
/* PAL SCES_532.85 near miss. BYTES 49/412 (24 words differ).
 * First differing words at +0x68, +0x6C, +0x78, +0x7C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_004F5C08 nonmatching/pal/game/func_004F5C08.c --diff
 */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 pad[0x78];
    int frame;
    u8 pad2[8];
    s16 count;
    u8 pad3[0x16A];
    u8 *objects[0];
} Scene;
extern Scene D_00237100;
extern void func_0046F6B8(u8 *);
extern void func_00470FD0(u8 *);
extern void func_004F5AF8(u8 *);
void func_004F5C08(void) {
    int i;
    for (i = 0; i < D_00237100.count; i++) {
        u8 *p = D_00237100.objects[i];
        int k;
        f32 t;
        vu0_q *path;
        vu0_q a, b;
        void (*update)(u8 *);
        *(f32 *)(p + 0x44) = D_00237100.frame * 0.5f;
        func_0046F6B8(p);
        k = D_00237100.frame >> 1;
        t = *(f32 *)(p + 0x44) - k;
        path = k + *(vu0_q **)(p + 0xAC);
        b = vu0_scale_f(path[1], t);
        a = vu0_scale_xyz(path[0], vu0_from_float(1.0f - t));
        *(vu0_q *)(p + 16) = vu0_add_xyz(a, b);
        if (*(s16 *)(p + 0xBC) == 0x2567) {
            union {
                vu0_q q;
                f32 f[4];
            } off;
            off.q = 0;
            off.f[0] = -4.0f;
            off.f[1] = 4.0f;
            off.f[2] = 8.0f;
            *(vu0_q *)(p + 16) = vu0_add_xyz(*(vu0_q *)(p + 16), off.q);
        }
        *(u16 *)(p + 0x32) = 0x1FF;
        p[0x64] = 255;
        if (*(s8 *)(p + 0x20) >= 0) {
            update = *(void (**)(u8 *))(p + 0xA8);
            if (update && !(*(u16 *)(p + 0x34) & 2))
                update(p);
        }
        p[0x56] = 255;
        func_00470FD0(p);
        if (*(s16 *)(p + 0xBC) == 10)
            func_004F5AF8(p);
    }
}
