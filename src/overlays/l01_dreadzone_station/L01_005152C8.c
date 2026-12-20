/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "vu0.h"

typedef struct {
    s32 mode;
    u8 pad[0x18];
} SlotState;

extern void func_L00_00629EA0(u8 *, s32, s32);
extern void func_004493E8(void *, void *, u8 *);
extern void func_0047B7F8(s32, s32, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern s32 func_L01_005154A0(u8 *);
extern void func_L01_005157B0(void);
extern void func_L01_005D73D0(s32, s32);
extern s32 func_L01_00626740(s32, u8 *);
extern SlotState D_003B6F78[];
extern u8 D_00222A9C;
extern u8 *D_003660F8[];
extern s32 D_0021DDB4;
s32 D_0021E814 = 0;

/* Act on the active actors tied to this object that are within 1.0 of it. */
void func_L01_005152C8(u8 *object)
{
    vu0_q vectors[2];
    vu0_q result;
    u8 *actor;
    u8 **slot;
    SlotState *state;
    s32 i;
    s32 value;
    s32 mode;
    f32 limit;

    if (func_L01_005154A0(object))
        return;

    func_L00_00629EA0(object, 14, -1);
    if (!func_L01_00626740(0, object))
        func_004E1F90(0, 4, object);
    if (object[0x20] != 1)
        return;

    func_004493E8(&D_00222A9C, func_L01_005157B0, object);
    limit = 1.0f;
    actor = D_003660F8[0];
    slot = D_003660F8;
    state = D_003B6F78;
    i = 0;
    do {
        if (actor && *(u8 **)(actor + 0x2EC) == object &&
            *(s16 *)(actor + 0x2FE) == 0 && *(s32 *)(actor + 0x25CC) != 20) {
            vu0_q a = *(vu0_q *)(actor + 0xA0);
            vu0_q b = *(vu0_q *)(object + 0x10);

            vu0_q t;

            __asm__("vsub.xyz %0, %0, %1\n\t"
                    "vmul.xyzw %0, %0, %0\n\t"
                    "vaddy.x %0, %0, %0y"
                    : "=j"(t) : "j"(a), "0"(b));
            __asm__("vsqrt Q, %1x\n\t"
                    "sqc2 %1, %0\n\t"
                    "vwaitq\n\t"
                    "vaddq.x %1, $vf0, Q\n\t"
                    "qmfc2.ni %2, %1"
                    : "=m"(vectors[0]), "+j"(t), "=r"(result));
            vectors[1] = t;
            if (vec_x(result) < limit && *(s32 *)(actor + 0x25CC) != 125) {
                func_0047B7F8(i, 12, 0x3228);
                if (*(s32 *)(*(u8 **)(actor + 0x2F00) + 0x1A4) & 0x10) {
                    value = 12;
                    mode = state->mode;
                    if (mode == value) {
                        mode = 2;
                        value = D_0021DDB4;
                        if (value != mode && D_0021E814 != mode)
                            func_L01_005D73D0(*(s32 *)(actor + 0x2F10), 24);
                    }
                }
            }
        }
        slot++;
        i++;
        state++;
        actor = *slot;
    } while (i < 10);
}
