/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad000[0x1D4];
    f32 field1D4;
    u8 pad1D8[0x4BF - 0x1D8];
    u8 f4BF;
    u8 pad4C0[8];
    void *f4C8;
    u8 pad4CC[0x10];
    u8 f4DC;
    u8 pad4DD[3];
    vu0_q previous;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0xE];
    s16 field32;
    u8 flags;
    u8 pad35;
    u16 f36;
    u8 pad38[0xAC - 0x38];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0;
    vu0_q fD0;
} Obj;

extern void moby_motion_update(u8 *);
extern void moby_update_tint(void *, s32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern s32 func_L00_0061E5D0(void *, s32, s32);
extern s32 func_L01_005B4EB0(void *, s32);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern void func_L01_00594B18(s32 *, s32, s32);
extern void moby_pack_render_fields(Obj *, u32, u64, u64, u64);
extern void func_0047ECC8(void *);

/* Updates motion, attached weapon and saved position each frame, and fades and tints the moby
   while the pvar byte at 0x4DC counts up. Returns 0 in states 14, 16 and 17. */
s32 func_L01_004C0F00(Obj *moby)
{
    Vars *pvars = moby->vars;
    vu0_q scratch[2], weight, delta, previous;

    if (moby->state == 16) {
        return 0;
    }
    moby_motion_update((u8 *)moby);
    if (moby->state == 14 || moby->state == 17) {
        return 0;
    }
    moby_update_tint(moby, 0);
    if (pvars->f4BF && pvars->f4C8) {
        moby_attach_to_joint(moby, pvars->f4C8, 3, 0);
    }
    if ((moby->flags ^ 1) & 1) {
        func_L00_0061E5D0(moby, 5, -1);
    }
    do {
        previous = pvars->previous;
        delta = moby->position;
        weight = vu0_ones();
        delta = vu0_sub_xyz(delta, previous);
        delta = vu0_square(delta);
        weight = vu0_sum_xyz(delta, weight);
    } while (0);
    scratch[1] = vu0_length_x(&scratch[0], weight, delta);
    if (30.0f < vu0_read_x(scratch[1])) {
        pvars->previous = moby->position;
    }
    func_L01_005B4EB0(moby, 0);
    func_L01_00593D50(moby, moby->field32, pvars->field1D4, 0.0f);
    if (pvars->f4DC) {
        s32 amount = pvars->f4DC;
        func_L01_00594B18(&amount, 0xFF, 5);
        pvars->f4DC = amount;
        if ((u8)pvars->f4DC < 0xFF) {
            f32 scale = (f32)amount / 255.0f;
            vu0_q a = moby->fC0;
            vu0_q b = moby->fD0;
            vu0_q f = vu0_float_x(scale);
            a = vu0_scale_xyz(a, f);
            b = vu0_scale_xyz(b, f);
            moby->fC0 = a;
            moby->fD0 = b;
        }
        moby_pack_render_fields(moby, 0xFF209010, 0xF, 0xF, 0);
        moby->f23 = 0x46 - (amount >> 3);
        moby->f36 |= 8;
    }
    if (moby->fBC == 0x2463) {
        func_0047ECC8(moby);
    }
    return 1;
}
