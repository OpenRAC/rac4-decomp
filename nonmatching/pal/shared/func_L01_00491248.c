/* cflags: -mno-split-addresses -mvu0-use-vf0-vf4 */
/* SIZE ours 900 / disc 940. Different spawn search scheduling, VU0 spills, and register allocation. PAL table and callee bindings need audit.
 * venv/Scripts/python.exe -B tools/check_func.py --version pal func_L01_00491248 nonmatching/pal/shared/func_L01_00491248.c --diff
 */
#include "vu0.h"

typedef struct {
    f32 x, y, z;
    u8 kind;
    u8 relative;
    u8 pad0E[2];
    vu0_q offset;
} SpawnArgs;

extern u8 *D_L01_00222D18[];
extern u8 *D_L01_00222EA0[];
extern u8 *D_L01_003660F8[];
extern s32 func_00472590(s32, s32);
extern void func_00473A88(u8 *, u8, s32);
extern s32 func_00453CE8(s32 *);
extern s32 func_L01_0056E308(void *);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, void *, s32);
extern void func_L01_00571E78(void *, void *, vu0_q, vu0_q *, s32, SpawnArgs *);

void func_L01_00491248(u8 *object)
{
    u8 *p = *(u8 **)(object + 0xAC);
    u8 *route;
    u8 *node;
    s32 length;
    SpawnArgs args;
    vu0_q destination, orientation;

    if (object[0x20] != 1) {
        return;
    }
    if (!(object[0xBE] & 1)) {
        object[0xBE] |= 1;
        if (p[0x2B]) {
            route = D_L01_00222D18[0] + *(s32 *)p * 0x30;
            p[0x2A] = func_00472590(0, *(s16 *)(route + 0x32) - 1);
        } else {
            p[0x2A] = 0;
        }
    }
    if (!func_00453CE8((s32 *)(p + 0x24))) {
        return;
    }
    if (func_L01_0056E308(*(void **)(p + 0x20))) {
        goto deactivate;
    }
    route = D_L01_00222D18[0] + *(s32 *)p * 0x30;
    length = *(s16 *)(route + 0x32);
    if (length <= 0) {
        func_00473A88(object, 0, -1);
        return;
    }
    node = D_L01_00222EA0[0] + (*(s32 **)(route + 0x40))[p[0x2A]] * 0x80;
    if (p[0x2B]) {
        p[0x2A] = func_00472590(0, length - 1);
    } else {
        p[0x2A]++;
        if (p[0x2A] >= length) {
            p[0x2A] = 0;
        }
    }

    if (*(s32 *)(p + 0xC) != -1) {
        args.offset = *(vu0_q *)(D_L01_00222EA0[0] + *(s32 *)(p + 0xC) * 0x80 + 0x30);
        args.z = *(f32 *)(p + 0x10);
        args.relative = 1;
    } else {
        args.x = *(f32 *)(p + 4);
        args.y = *(f32 *)(p + 8);
        args.relative = 0;
    }
    args.kind = p[0x18];
    destination = *(vu0_q *)(node + 0x30);
    if (p[0x2C]) {
        s32 count = 0;
        s32 selected;
        s32 i;

        for (i = 0; i < 10; i++) {
            if (D_L01_003660F8[i] != NULL) {
                count++;
            }
        }
        selected = func_00472590(0, count - 1);
        for (i = 0; i < 10; i++) {
            u8 *player = D_L01_003660F8[i];
            if (player != NULL) {
                if (selected > 0) {
                    selected--;
                } else if (*(s32 *)(player + 0x2F0) != 0) {
                    union {
                        f32 value;
                        s32 bits;
                    } distance;
                    vu0_q delta, bottom, top, scalar;

                    distance.value = (f32)func_00472590(8, 58);
                    delta = *(vu0_q *)(player + 0x150);
                    __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(distance.bits));
                    __asm__("vmulx.xyz %0, %0, %1x\n\tvsub.z %0, $vf0, $vf0"
                            : "+&j"(delta) : "j"(scalar));
                    bottom = *(vu0_q *)(player + 0xA0);
                    __asm__("vadd.xyz %0, %0, %1" : "+j"(bottom) : "j"(delta));
                    top = bottom;
                    __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(0x41A00000));
                    __asm__("vaddx.z %0, %0, %1x" : "+j"(top) : "j"(scalar));
                    __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(0x40400000));
                    __asm__("vaddx.z %0, %0, %1x" : "+j"(bottom) : "j"(scalar));
                    if (!func_004416B0(&top, &bottom, 2, *(void **)(player + 0x2EF0), 0)) {
                        destination = *(vu0_q *)(player + 0xA0);
                        __asm__("vadd.xyz %0, %0, %1" : "+j"(destination) : "j"(delta));
                        __asm__("qmtc2 %1, %0" : "=j"(scalar) : "r"(0x41A00000));
                        __asm__("vaddx.z %0, %0, %1x" : "+j"(destination) : "j"(scalar));
                    }
                }
            }
        }
    }

    orientation = *(vu0_q *)(node + 0x70);
    func_L01_00571E78(*(void **)(p + 0x1C), *(void **)(p + 0x20), destination, &orientation, 1, &args);
    *(s32 *)(p + 0x24) = (*(s32 *)(p + 0x14) * 5 + 2) / 6;
    if (!func_L01_0056E308(*(void **)(p + 0x20))) {
        return;
    }
deactivate:
    *(void **)(p + 0x20) = NULL;
    p[0x28] = 0;
    *(void **)(p + 0x1C) = NULL;
    func_00473A88(object, 0, -1);
}
