#include "common.h"
#include "vu0.h"
typedef int u128 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, w;
} Vec4 __attribute__((aligned(16)));

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad00[0x10];
    u128 position;
    u8 pad20[4];
    MobyClass *cls;
    u8 pad28[8];
    u8 f30;
    u8 pad31;
    s16 f32_;
    u8 pad34[0x3C];
    f32 f70;
    u8 pad74[0x38];
    struct Vars *vars;
    u8 padB0[0x10];
    u8 matrix[0x30];
    u128 rotation;
} Moby;

struct Vars {
    f32 scale;
    f32 reach;
    f32 z;
    s32 colour;
    u8 fade;
};

extern Moby *func_0046B930(s32, s32);
extern void func_00476C38(Moby *);
extern void func_004700B0(Moby *, s32, s32, s32);
extern f32 func_00472690(void);
extern u128 func_0047ACC0(u128, s32);
extern void func_0047AF68(void *, u128, void *);
extern void func_00476D60(void *, void *);
extern void func_004706F0(Moby *);
extern s32 D_0021DDB8;
extern s32 D_0021EE28;

/* Spawns a ring effect at a point, facing the given rotation or the local gravity.
 * The do-while (0) around the position copy gives pos its register; plain wording does not. */
Moby *func_00414D50(Vec4 *pos, Vec4 *rotation, s32 unused, u8 fade, f32 scale) {
    u128 basis[3];
    Moby *moby;
    struct Vars *vars;

    moby = func_0046B930(0x307, 0x80);
    if (moby != 0) {
        vars = moby->vars;
        func_00476C38(moby);
        func_004700B0(moby, 0x28, 0x28, 0x46);
        vars->scale = scale;
        vars->colour = D_0021DDB8;
        vars->reach = scale * 2.85f;
        vars->z = vu0_lane_z(*(vu0_q *)pos);
        vars->fade = fade;
        moby->f30 = 0xFF;
        moby->f32_ = 0x40;
        moby->f70 = moby->cls->scale * vars->scale;
        do {
            moby->position = *(u128 *)pos;
        } while (0);
        *(f32 *)((u8 *)moby + 0xF8) = func_00472690();
        if (rotation->x != 0.0f || rotation->y != 0.0f || rotation->z != 0.0f) {
            moby->rotation = *(u128 *)rotation;
        } else if (D_0021EE28 != 0) {
            u128 up = func_0047ACC0(moby->position, 0);
            func_0047AF68(moby->matrix, up, basis);
            func_00476D60(moby->matrix, &moby->rotation);
        }
        func_004706F0(moby);
    }
    return moby;
}
