/* Not matching yet: BYTES 14/472 (tools/try_func.py func_00427088 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"
#include "pal/message_00420E50.h"

typedef struct Player {
    u8 pad0[0x20];
    vu0_q f20;
    u8 pad30[0x70];
    vu0_q fA0;
    u8 padB0[0x19D0];
    vu0_q f1A80;
    u8 pad1A90[0x50];
    s32 f1AE0;
    u8 pad1AE4[0xC00];
    u8 *f26E4;
    u8 pad26E8[0x608];
    vu0_q f2CF0;
    u8 pad2D00[0x1FC];
    vu0_q *f2EFC;
} Player;

typedef struct Info {
    u8 pad0[0x20];
    void *f20;
    u8 pad24[4];
    s32 f28;
    u8 pad2C[0x14];
    Player *f40;
    s32 f44;
} Info;

typedef struct Object {
    u8 pad0[0xAC];
    Info *fAC;
} Object;

extern s32 D_00220B98;
void func_0046C978(Object *, s32, vu0_q *);
s32 func_0054A7E0(u8 *, s32);
s32 func_00511298(void *);
s32 func_00427278(void);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The squared distance between two points. */
static __inline__ f32 distance2(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q delta = vu0_sub_xyz(a, b);
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(delta, delta), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* The x and y lanes of a vector: a word from memory and a float. */
#define load_word_float(word, value)                                              \
    __extension__({                                                               \
        vu0_q pair_;                                                              \
        s32 x_, y_;                                                               \
        __asm__("lw %1, %3\n\tmfc1 %2, %4\n\tpextlw %0, %2, %1"                    \
                : "=r"(pair_), "=r"(x_), "=r"(y_) : "m"(word), "f"(value));       \
        pair_;                                                                    \
    })

/* Fills a shot message: the direction from the muzzle to the aimed point, the weapon's level and the target's ID. */
void func_00427088(Object *self, Message *out) {
    if (out->type == 8) {
        Info *info = self->fAC;
        vu0_q dir = info->f40->f20;

        if (info->f40->f1AE0 != 0) {
            vu0_q muzzle;
            vu0_q aim;

            func_0046C978(self, 0, &muzzle);
            aim = info->f40->f1A80;
            if (distance2(aim, info->f40->fA0) < 150.0f) {
                vu0_q ahead = vu0_scale_xyz(info->f40->f2CF0, vu0_const_x(0x42200000));

                aim = vu0_add_xyz(*info->f40->f2EFC, ahead);
            }
            dir = unit_of(vu0_sub_xyz(aim, muzzle));
        }
        vec_unpack(out->direction, dir);
        out->value += func_0054A7E0(info->f40->f26E4, 4) * 10;
        if (info->f20 != 0) {
            f32 owner;

            out->id = func_00511298(info->f20);
            owner = func_00427278();
            vec_unpack(out->position, vu0_join(load_word_float(info->f44, owner), vu0_load_z(info->f28)));
        } else {
            out->id = D_00220B98;
        }
    }
}
