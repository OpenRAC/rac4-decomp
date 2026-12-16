/* cflags: @divpad */
#include "common.h"

typedef struct Type2 Type2;
struct Type2 {
    struct Type3 *f0;
    f32 f4;
    s32 f8;
    u16 fC;
    char padE[2];
    Type2 *f10;
    char pad14;
    u8 f15;
    u8 f16;
    u8 f17;
    f32 f18;
    f32 f1C;
};

typedef struct Type4 {
    u16 f0;
    u16 f2;
} Type4;

typedef struct Type3 {
    char pad0[0x11];
    u8 f11;
    u8 f12;
    char pad13[0xD];
    Type4 f20[0];
} Type3;

typedef struct Type1 {
    char pad0[0x24];
    void *f24;
    char pad28[0x18];
    Type3 *f40;
    f32 f44;
    f32 f48;
    u16 f4C;
    char pad4E[2];
    Type2 *f50;
    u8 f54;
    u8 f55;
    char pad56[2];
    s32 f58;
    char pad5C[0x10];
    u8 f6C;
    u8 f6D;
} Type1;

extern void *func_0046EFE0(u8 *object);
extern void func_0046FBA0(void *a0, void *a1);
extern void func_0046F068(u8 *entry);
extern void func_0046EDD8(u8 *arg0);

/* Fade the blend weight, then unlink and free the record when it expires. */
void func_0046F220(Type1 *arg0, Type2 *arg1, s32 arg2) {
    Type2 **p;
    Type2 *cur;

    if (arg2 > 0) {
        arg1->f1C = 1.0f / arg2;
        arg1->f18 -= arg1->f1C;
        if (!(arg1->f18 <= 0.0f)) {
            return;
        }
    }
    p = &arg0->f50;
    while (1) {
        cur = *p;
        if (cur == NULL) {
            break;
        }
        if (cur == arg1) {
            *p = arg1->f10;
            func_0046F068((u8 *)arg1);
            break;
        }
        p = &cur->f10;
    }
}

static inline Type4 *anim_keys(Type3 *anim) {
    return anim->f20;
}

/* Set the animation and frame key. Keep the previous pose for a multi-frame blend. */
void func_0046F2B0(Type1 *obj, Type3 *anim, s32 arg2, f32 frame, s32 count) {
    Type2 *e;
    Type2 **p;
    Type2 *cur;
    f32 inv;

    if (count >= 2) {
        e = func_0046EFE0((u8 *)obj);
        if (e != NULL) {
            inv = 1.0f / count;
            e->f10 = obj->f50;
            obj->f50 = e;
            e->f0 = obj->f40;
            e->f4 = obj->f44;
            e->f8 = 0;
            e->fC = obj->f4C;
            e->f15 = obj->f55;
            e->f16 = 0xFF;
            e->f18 = 1.0f - inv;
            e->f17 = 0xFF;
            e->f1C = inv;
            func_0046FBA0(e, obj->f24);
        }
    } else {
        p = &obj->f50;
        while (*p != NULL) {
            cur = *p;
            if (cur->f1C > 0.0f) {
                *p = cur->f10;
                func_0046F068((u8 *)cur);
            } else {
                p = &cur->f10;
            }
        }
    }
    obj->f54 = arg2;
    obj->f40 = anim;
    obj->f48 = 1.0f;
    obj->f44 = frame;
    obj->f55 = 0;
    obj->f4C = anim_keys(anim)[(s32)frame].f0;
    obj->f6C = anim->f12;
    obj->f6D = anim->f11;
    if (obj->f58 != 0) {
        func_0046EDD8((u8 *)obj);
    }
}
