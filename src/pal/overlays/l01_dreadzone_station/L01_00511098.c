/* cflags: -mvu0-use-vf0-vf5 @divpad -malign-jumps=2 -malign-loops=2 */
/* PAL version of func_L01_0050EE88: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"

extern s32 func_004416B0(vu0_q *, vu0_q *, s32, u8 *, void *);
extern void func_00449A28(void *, void (*)(void *), void *);
extern s32 func_00453CE8(s32 *);
extern char *func_004546C8(int);
extern s32 func_00461970(const void *, f32, f32, f32, f32, f32);
extern void func_0046C6B0(void *);
extern void func_00470FD0(void *);
extern f32 func_00472EB8(f32, f32);
extern void func_L01_00591BD8(void *, u8, s32);
extern void func_00474B88(void *, s32, s32, vu0_q, f32);
extern void func_004E2A48(s32);
extern s32 func_004E2F98(s32, s32, s32, s32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern s32 func_L01_00511758(u8 *, u8 *);
extern void func_L01_0050F848(s32, void *);
extern void func_L01_00511A80(u8 *, u8 *);
extern void func_L01_00511CA8(u8 *, u8 *);
extern void func_L01_00511F30(void *);
extern void func_L01_005104E8(u8 *);
extern void func_L01_0055BAE8(void *, vu0_q, void *);

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    vu0_q f30;
    vu0_q f40;
} Type2;

extern u8 *D_L01_003660F8[];
extern CollContext D_L01_00242440;
extern u8 D_L01_00222C28[4];
extern u8 D_L01_00222B9C[4];
s32 D_00222828 = -1;

static __inline__ s32 func_L01_00511098_owner(s32 index)
{
    if (index >= 0) {
        u8 *player = D_L01_003660F8[index];
        index = player ? *(s32 *)(player + 0x2F14) : -1;
    } else {
        index = -1;
    }
    return index;
}

static __inline__ s32 func_L01_00511098_check(CollContext *context) {
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ void func_0050EE88_restore(u8 *obj)
{
    u8 *parent = *(u8 **)(obj + 0xB8);
    if (parent && *(s16 *)(parent + 0xBC) == 0x2510) {
        u8 *data = *(u8 **)(parent + 0xAC);
        if (data) {
            u8 *child = *(u8 **)(data + 0x618);
            if (child) {
                *(s32 *)(child + 0x98) = *(s32 *)(*(u8 **)(child + 0x24) + 0x10);
                func_00470FD0(*(u8 **)(data + 0x618));
            }
        }
    }
}

/* Update the object's movement, collision and state transitions. */
void func_L01_00511098(u8 *obj)
{
    Type2 query;
    vu0_q start;
    u8 *data;
    u8 *parent;
    u8 state;

    do {
        start = *(vu0_q *)(obj + 0x10);
        data = *(u8 **)(obj + 0xAC);
    } while (0);
    parent = *(u8 **)(obj + 0xB8);

    if (parent && *(s16 *)(parent + 0xBC) == 0x2510) {
        u8 *other = *(u8 **)(parent + 0xAC);
        if (other) {
            u8 *child = *(u8 **)(other + 0x618);
            if (child) {
                *(s32 *)(child + 0x98) = 0;
                func_00470FD0(*(u8 **)(other + 0x618));
            }
        }
    }

    state = obj[0x20];
    switch (state) {
    case 1:
    case 2: {
        s32 active = 0;
        u8 *entry = (u8 *)func_004546C8(*(s16 *)(data + 0x24));
        vu0_q dir;
        vu0_q velocity;
        vu0_q norm, scale, scaled;
        s32 length;
        s32 hit;
        s32 count;
        u8 *ignore;
        vu0_q *position;
        vu0_q *origin;
        Type2 *params;

        if (entry && obj == *(u8 **)(entry + 0x1C))
            active = entry[0x10] != 0;
        if (!active)
            *(s16 *)(data + 0x24) = func_004E2F98(1, 4, (s32)obj, 0x2510);

        count = ++*(s32 *)data;
        if (count >= 1001) {
            func_L01_00511CA8(obj, data);
            func_L01_00591BD8(obj, 3, -1);
            do {
                entry = (u8 *)func_004546C8(*(s16 *)(data + 0x24));
            } while (0);
            if (entry && obj == *(u8 **)(entry + 0x1C) && entry[0x10]) {
                func_004E2A48(*(s16 *)(data + 0x24));
                *(s16 *)(data + 0x24) = -1;
            }
        }
        func_L01_0050F848((s32)obj, data);
        func_L01_00511A80(obj, data);

        do {
            velocity = *(vu0_q *)(data + 0x40);
            __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(norm));
        } while (0);
        __asm__("vmove.xyzw %0, %2\n\tqmtc2.ni %3, %1"
                : "=j"(dir), "=j"(scale) : "j"(velocity), "r"(1.5f));
        __asm__("vmul.xyzw $vf2, %1, %1\n\t"
                "vadday.x ACC, $vf2, $vf2y\n\tvmaddz.x %0, %0, $vf2z"
                : "+j"(norm) : "j"(dir) : "vf2");
        __asm__("vrsqrt Q, %1x, %2x\n\tqmfc2.ni %0, %2"
                : "=r"(length) : "j"(scale), "j"(norm));
        query.f30 = norm;
        if (length)
            __asm__("vwaitq\n\tvmove.xyzw %0, %1\n\tvmulq.xyz %0, %0, Q"
                    : "+j"(dir) : "j"(velocity));
        else
            __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(dir));
        params = &query;
        __asm__("qmfc2.ni %0, %1" : "=r"(scaled) : "j"(dir));
        func_00474B88(params, (s32)obj, 0x80800, scaled, *(f32 *)(data + 0x14));

        position = (vu0_q *)(obj + 0x10);
        origin = &start;
        ignore = *(u8 **)(obj + 0xB8);
        params = &query;
        query.f28 = *(s32 *)(data + 4);
        func_004EF038(func_L01_00511098_owner(*(s32 *)(data + 8)));
        hit = func_004416B0(origin, position, 0x1000, ignore, params);

        if (hit) {
            if (func_L01_00511098_check(&D_L01_00242440)) {
                u8 *entry = D_L01_00242440.entry;
                if ((u8)(entry[0x20] ^ 3) == 0) {
                    func_L01_00591BD8(entry, 4, -1);
                }
            }
        }
        func_004EF188();
        if (hit && func_L01_00511758(obj, data)) {
            func_L01_00511CA8(obj, data);
            *(u8 **)(data + 0x2C) = obj;
            func_L01_00591BD8(obj, 3, -1);
        }
        func_L01_005104E8(obj);
        if (D_00222828 == -1) {
            f32 y = func_00472EB8(0.75f, 1.0f);
            f32 size = func_00472EB8(0.1f, 0.35f);
            D_00222828 = func_00461970(obj + 0x10, 5.0f, 0.0f, y, 0.35f, size);
        }
        break;
    }
    case 3:
        if (func_00453CE8((s32 *)data)) {
            u8 *entry;
            func_0050EE88_restore(obj);
            entry = (u8 *)func_004546C8(*(s16 *)(data + 0x24));
            if (entry && obj == *(u8 **)(entry + 0x1C) && entry[0x10]) {
                func_004E2A48(*(s16 *)(data + 0x24));
                *(s16 *)(data + 0x24) = -1;
            }
            func_0046C6B0(obj);
            return;
        }
        break;
    }
    func_L01_0055BAE8(D_L01_00222C28, *(vu0_q *)(obj + 0x10), data + 0x450);
    func_0050EE88_restore(obj);
    func_00449A28(D_L01_00222B9C, func_L01_00511F30, obj);
}
