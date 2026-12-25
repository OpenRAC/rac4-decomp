/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 20/1004 (7 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00424A38 nonmatching/pal/shared/func_L01_00424A38.c --diff */
#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x46];
    u8 kind;
} MobyClass;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[4];
    MobyClass *class;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    void *vars;
    u8 padB0[0xBC - 0xB0];
    u16 kind;
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 height;
} ObjectInfo;

typedef struct {
    u8 pad00[0x2EF0];
    Moby *moby;
} Player;

typedef struct {
    vu0_q direction;
    void *source;
    s32 flags;
    u8 level, effect;
    u16 kind;
    f32 damage;
    s32 delay;
    s32 pad24[3];
} Damage;

typedef struct {
    u8 pad00[0x9C];
    Moby *owner;
    s32 state;
    u8 padA4[0xC];
} Arc;

typedef struct {
    s128 point;
} Contact;

extern Player *D_0021EE38;
extern s32 D_00222B9C;
extern s32 D_00223220;
extern Contact D_00239860;
extern s32 D_L01_00221234;
extern f32 D_L01_00223C8C;
extern Moby *D_L01_00247900[];
extern Arc D_L01_00396410[];

extern s32 func_004EEE78(s32);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);
extern s32 func_00453CE8(void *);
extern s32 func_L00_005A81B0(vu0_q *, s32, Moby *, s32, f32);
extern ObjectInfo *func_00476F70(Moby *);
extern void func_004EB0F8(vu0_q *, vu0_q *, s32);
extern void func_L01_004252B0(Moby *, vu0_q *, s32);
extern void func_L01_004254F8(Moby *);
extern void func_00474B88(Damage *, Moby *, s32, vu0_q, f32);
extern void func_00474D60(Moby *, Damage *);
extern f32 func_00472F70(void);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, s32);
extern void func_L01_00424E28(Moby *);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_0046C6B0(Moby *);

static __inline__ void put(vu0_q *to, vu0_q v) {
    *to = v;
}

static __inline__ s32 is_machine(MobyClass *class) {
    return class->kind == 5;
}

/* A shock source: hurts every machine in reach and draws an arc to each, plus one arc in a random direction. */
void func_L01_00424A38(Moby *moby) {
    void *vars = moby->vars;
    s32 i;

    if (func_004EEE78(0)) {
        func_004EEDC8__pal(&moby->pos, &moby->pos, 0);
    }
    if (func_00453CE8(vars) == 0) {
        s32 count = func_L00_005A81B0(&moby->pos, 1, moby, 0, D_L01_00223C8C);
        vu0_q end;
        f32 yaw, pitch;

        if (count != 0) {
            for (i = 0; i < count; i++) {
                ObjectInfo *info = func_00476F70(D_L01_00247900[i]);

                if (info != 0 && (D_L01_00247900[i]->flags & 0x4000) &&
                    D_L01_00247900[i] != D_0021EE38->moby && D_L01_00247900[i] != 0 &&
                    D_L01_00247900[i]->class != 0 && is_machine(D_L01_00247900[i]->class)) {
                    vu0_q up, target;

                    func_004EB0F8(&moby->pos, &up, 0);
                    up = vu0_resize_at(&up, info->height);
                    target = vu0_add_xyz(D_L01_00247900[i]->pos, up);
                    func_L01_004252B0(moby, &target, 4);
                    {
                        Damage damage;
                        vu0_q away, push;

                        away = vu0_sub_xyz(D_L01_00247900[i]->pos, moby->pos);
                        away = vu0_resize_own(away, 1.5f);
                        push = vu0_copy(away);
                        damage.direction = vu0_resize_copy(damage.direction, 2.0f);
                        func_00474B88(&damage, moby, 0x8800, push, 1.0f);
                        damage.direction = push;
                        damage.direction = vu0_set_w(damage.direction, vu0_w_bits(0x45AFDF66));
                        damage.delay = 1;
                        damage.level = 5;
                        damage.effect = 3;
                        damage.kind = D_L01_00247900[i]->kind;
                        func_00474D60(D_L01_00247900[i], &damage);
                    }
                }
            }
        }
        yaw = func_00472F70();
        pitch = func_00472F70();
        put(&end, func_004FF8C0(&D_00223220, D_L01_00223C8C, yaw, pitch));
        end = vu0_add_xyz(end, moby->pos);
        if (func_004416B0(&moby->pos, &end, 0, moby, 0)) {
            *(s128 *)&end = D_00239860.point;
        }
        func_L01_004252B0(moby, &end, 4);
        func_L01_004254F8(moby);
        func_00449A28(&D_00222B9C, func_L01_00424E28, moby);
    } else {
        s32 arc;

        for (arc = 0; arc < D_L01_00221234; arc++) {
            D_L01_00396410[arc].owner = 0;
        }
        func_0046C6B0(moby);
    }
}
