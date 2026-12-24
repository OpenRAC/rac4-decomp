/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x74];
    s32 kind;
    u8 pad78[0x204 - 0x78];
    u8 *f204;
    u8 *f208;
} Level;

extern Level D_0023F600;
extern u8 D_00222A9C[4];
extern u8 D_00222B20[4];
extern u8 D_003B3C80[];
extern u8 D_003B3CA0[];
extern u8 D_003B3CC0[];
extern u8 D_003B3CE0[];
extern u8 D_003B3D00[];
extern u8 D_003B3D20[];
extern vu0_q D_0021E2D0;
vu0_q *D_0021E2E0[1] = { &D_0021E2D0 };
extern void func_L01_0052D098(u8 *, s32);
extern void func_L01_0052DA08(void);
extern void func_004493E8(void *, void (*)(void), u8 *);
extern void func_L01_00552B30(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);

/* Picks the screen layout for the current level kind, registers its two draw hooks and, on three kinds, emits the glow. */
void func_L01_0052E520(void) {
    u8 *first;
    u8 *second;
    s32 kind;

    if (D_0023F600.kind == 0x69) {
        func_L01_0052D098(D_003B3C80, 1);
    } else if (D_0023F600.kind == 0xDC) {
        func_L01_0052D098(D_003B3CA0, 1);
    } else if ((u32)(D_0023F600.kind - 0x14F) < 0xD) {
        func_L01_0052D098(D_003B3CC0, 0);
    } else if (D_0023F600.kind == 0x226) {
        func_L01_0052D098(D_003B3CE0, 1);
    } else if (D_0023F600.kind == 0x30C) {
        func_L01_0052D098(D_003B3D00, 1);
    } else if (D_0023F600.kind == 0x8E8) {
        func_L01_0052D098(D_003B3D20, 1);
    }
    second = D_0023F600.f208;
    first = D_0023F600.f204;
    func_004493E8(D_00222A9C, func_L01_0052DA08, second);
    func_004493E8(D_00222A9C, func_L01_0052DA08, first);
    kind = D_0023F600.kind;
    if (kind == 0x774 || kind == 0x79E || kind == 0x7A6) {
        vu0_q *frame = (vu0_q *)(first + 0xC0);
        vu0_q pos;

        pos = *(vu0_q *)(first + 0x10);
        pos = vu0_add_xyz(pos, vu0_scale_xyz(frame[2], vu0_const_x(0x3FB33333)));
        pos = vu0_sub_xyz(pos, vu0_scale_xyz(frame[1], vu0_const_x(0x3DA3D70A)));
        func_L01_00552B30(D_00222B20, pos, *D_0021E2E0[0], 0.05f, 0.016666668f, 0.0f, 0xA, 0xF, 0x1E, 0x40003CFF, 0);
    }
}
