#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Mat3 {
    u128 r[3];
} Mat3;

typedef struct AttachmentState {
    u8 f0;
    char pad1[3];
    s16 f4;
    s16 f6;
    s8 positionBone;
    s8 rotationBone;
} AttachmentState;

typedef struct Obj {
    char pad0[0x10];
    u128 position;
    u8 state;
    char pad21[0x49];
    u16 age;
    char pad6C[0x40];
    AttachmentState *attachment;
    char padB0[0x8];
    struct Obj *parent;
    char padBC[0x4];
    Mat3 rotation;
    Mat3 offset;
} Obj;

static inline void mat3_copy(Mat3 *dst, Mat3 *src)
{
    dst->r[0] = src->r[0];
    dst->r[1] = src->r[1];
    dst->r[2] = src->r[2];
}

extern void func_00473A88(Obj *, u8, s32);
extern void func_0046C880(Obj *, s32, void *);
extern void func_00476D60(void *, void *);
extern void func_0046C978(Obj *, s32, void *);
extern void func_L01_00432C40(Obj *);
extern s32 func_00453508(s16 *);
extern void func_0046BDD0(Obj *);
extern void func_L01_004329D0(void *);
extern s32 D_00222A9C;
extern void func_004493E8();

#define OBJECT_ACTIVE(obj) ((obj) != NULL && (obj)->state != 0xFE && (obj)->state != 0xFD)

/* Follow the parent's transform while attached. Recheck the parent after the matrix update. */
void func_L01_00432D58(Obj *o)
{
    AttachmentState *s = o->attachment;
    struct {
        Mat3 rotation;
        u128 position;
    } transform;
    s32 a, b;

    if (++o->age > 0x96) {
        func_00473A88(o, 3, -1);
    }
    if (!OBJECT_ACTIVE(o->parent)) {
        o->parent = NULL;
    }
    if (o->state != 3) {
        if (OBJECT_ACTIVE(o->parent) && s->rotationBone >= 0) {
            func_0046C880(o->parent, s->rotationBone, &transform);
            func_00476D60(&transform, &o->offset);
            mat3_copy(&o->rotation, &transform.rotation);
        }
        if (OBJECT_ACTIVE(o->parent) && s->positionBone >= 0) {
            func_0046C978(o->parent, (u8)s->positionBone, &o->position);
        }
    }

    switch (o->state) {
    case 0:
        func_00473A88(o, 1, -1);
        break;
    case 1:
        if ((s->f0 ^ 1) & 1) {
            func_L01_00432C40(o);
        }
        s->f4 = 0xF;
        s->f6 = 0x13;
        func_00473A88(o, 2, -1);
        break;
    case 2:
        a = func_00453508(&s->f6) != 0;
        b = func_00453508(&s->f4) != 0;
        if (a && b) {
            func_00473A88(o, 3, -1);
        } else {
            func_004493E8(&D_00222A9C, func_L01_004329D0, o);
        }
        break;
    case 3:
        func_0046BDD0(o);
        break;
    }
}
