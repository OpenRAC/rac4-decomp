#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q posA0;
    u8 padB0[0x1C0];
    vu0_q pos270;
    u8 pad280[0x2464];
    u8 *unk26E4;
} Obj;

typedef void (*Handler)(Obj *obj, f32 *a, f32 *b, s32 mask1, s32 mask2);

extern s32 D_0021EE54;
extern s32 func_00548DA0(u8 *a0, s32 a1);
extern s16 func_00547D58(s32 arg0, s32 arg1);
extern void *func_0046D428(s32 object_class, s32 selector, s32 unused);

/* Collect two bit masks over slots 1..19 and pass them with two positions to a class handler. */
void func_0051B9A0(Obj *obj)
{
    s32 i;
    s32 mask1 = 0;
    s32 mask2 = 0;
    Handler *h;
    f32 a[3];
    f32 b[3];

    for (i = 1; i < 0x14; i++) {
        if (i == 0x10 || i == 0xD || i == 0xE) {
            continue;
        }
        if (D_0021EE54 == 1 && (i == 0x12 || i == 0x13)) {
            continue;
        }
        if (func_00548DA0(obj->unk26E4, i)) {
            mask1 |= 1 << i;
        }
        if (func_00547D58((s32)obj->unk26E4, i) > 0) {
            mask2 |= 1 << i;
        }
    }
    if (mask1) {
        h = func_0046D428(0x1AFC, 0, 0xC);
        if (h != NULL && *h != NULL) {
            vec_unpack(a, obj->posA0);
            vec_unpack(b, obj->pos270);
            (*h)(obj, a, b, mask1, mask2);
        }
    }
}
