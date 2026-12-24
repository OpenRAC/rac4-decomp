/* cflags: @divpad -mvu0-use-vf0-vf5 */

#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 f19;
    u16 f1A;
    u8 pad1C[0x14];
} Damage;

extern void func_004742D8(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void func_004742B0(void *, void *, s32, f32, vu0_q);
extern void func_00473A88(void *, s32, s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, void *);
extern void func_004EE000(s32);
extern void func_004EE150(void);
extern s32 func_L00_005A7230(vu0_q *, s32, s32, void *, f32);
extern void func_004493E8(void *, void (*)(void), void *);
extern s32 func_0041B500(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0046BDD0(void *);
extern void func_L01_004DF090(void);

extern u8 D_00222A9C[4];
extern s32 D_00222B50[2];
extern CollContext D_00242340;

/* Whether what was hit is alive and of one of two kinds. */
static __inline__ s32 is_target(CollContext *context) {
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for something between two points. */
static __inline__ s32 sweep(vu0_q *from, vu0_q *to, s32 owner, Damage *damage) {
    func_004EE000(-1);
    return func_00441088(from, to, 0, owner, damage);
}

/* Update of a thrown shot: moves it by its velocity, hands damage to whatever it hits and bursts after 240 frames. */
void func_L01_004DE980(u8 *object) {
    Damage damage;
    vu0_q next;
    u8 *data = *(u8 **)(object + 0xAC);
    s32 hit;
    s32 age = *(s32 *)(data + 0x24) + 1;

    *(s32 *)(data + 0x24) = age;
    if (age >= 241) {
        func_004742D8(object, *(vu0_q *)(object + 0x10), 0x801, 0, 0.6f, *(f32 *)(data + 0x14), 0.0f, 1, 0);
        func_00473A88(object, 1, -1);
    }
    switch (object[0x20]) {
    case 0:
        next = vu0_add_xyz(*(vu0_q *)(object + 0x10), *(vu0_q *)data);
        func_004742B0(&damage, object, 1, *(f32 *)(data + 0x14), *(vu0_q *)data);
        damage.f1A = *(u16 *)(object + 0xBC);
        hit = sweep((vu0_q *)(object + 0x10), &next, *(s32 *)(object + 0xB8), &damage);
        if (hit) {
            if (is_target(&D_00242340)) {
                u8 *entry = D_00242340.entry;

                if ((u8)(entry[0x20] ^ 3) == 0)
                    func_00473A88(entry, 4, -1);
            }
        }
        func_004EE150();
        if (hit) {
            if (D_00242340.entry != 0) {
                if (D_00242340.entry != *(u8 **)(data + 0x10)) {
                    vu0_q saved[2];
                    Damage struck;
                    vu0_q push = vu0_resize_copy_in(*(vu0_q *)data, 6.0f, saved);

                    func_004742B0(&struck, object, 0x801, *(f32 *)(data + 0x14), push);
                    struck.f19 = 1;
                    struck.f1A = *(u16 *)(object + 0xBC);
                    struck.f18 = 0;
                    func_L00_005A7230((vu0_q *)(object + 0x10), 0, *(s32 *)(object + 0xB8), &struck, 0.6f);
                    func_00473A88(object, 1, -1);
                    return;
                }
            } else {
                vu0_q push = vu0_resize_copy(*(vu0_q *)data, 6.0f);
                Damage struck;

                func_004742B0(&struck, object, 0x801, *(f32 *)(data + 0x14), push);
                struck.f19 = 1;
                struck.f1A = *(u16 *)(object + 0xBC);
                struck.f18 = 0;
                func_L00_005A7230((vu0_q *)(object + 0x10), 0, *(s32 *)(object + 0xB8), &struck, 0.6f);
                func_00473A88(object, 1, -1);
                return;
            }
        }
        *(vu0_q *)(object + 0x10) = next;
        break;
    case 1:
        func_0041B500(*(vu0_q *)(object + 0x10), 0, 3, 3, 3, 3, 3, 0, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
            0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
        func_0046BDD0(object);
        return;
    }
    func_004493E8(D_00222A9C, func_L01_004DF090, object);
}
