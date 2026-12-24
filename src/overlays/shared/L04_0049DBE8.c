/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x47];
    u8 state;
    u8 pad68[0x44];
    u8 *vars;
    u8 padB0[0x40];
    f32 pitch;
    f32 roll;
} Moby;

extern s32 D_0021DE10;
extern s32 D_0021E694[1];
extern s32 D_0021E698;
extern u8 D_00222550[4];
extern u8 D_L04_003A4640[];
extern s32 func_004534D0(void *);
extern s32 func_00453568(void *);
extern s32 func_0045D9C8(s16, s16, s32);
extern f32 func_004725D8(f32, f32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern void func_L01_006B1D68(void *, Moby *, s32, void *);
extern void func_L04_00498088(Moby *);
extern void func_L04_00498938(Moby *, void *, s32, s32, s32);
extern void func_L04_0049CB00(void *, s32);
extern void func_L04_0049CBF0(void *, s32);
extern void func_L04_0049CCE8(Moby *);
extern void func_L04_0049D108(Moby *);
extern void func_L04_0049D2F8(Moby *);
extern void func_L04_0049D5D8(Moby *);

/* Lets the object sink and tilt while its timer runs, with a sound and a shake at the start, then moves its parts. */
void func_L04_0049DBE8(Moby *moby) {
    u8 *vars = moby->vars;
    u8 *data = *(u8 **)(vars + 0x2D0);
    s32 time;

    if (moby->state == 0xB || (moby->state == 9 && (*(u16 *)(vars + 0x314) & 8))) {
        if (moby->state == 0xB) {
            time = *(s32 *)(data + 0x2C8);
            func_004534D0(data + 0x2C8);
        } else {
            time = *(vars + 0x2D6);
            func_00453568(vars + 0x2D6);
        }
        if (time >= 0xB2) {
            if (time == 0xB4) {
                func_004E1F90(0xD, 0, moby);
                if (D_0021E694[0] == 0 && D_0021E698 == 0 && D_0021DE10 == 4) {
                    func_0045D9C8(0x26C1, 0x6A, 2);
                }
            }
            func_004725D8(-1.5f, 1.5f);
            func_004725D8(-1.5f, 1.5f);
            func_004725D8(-1.0f, 0.0f);
            func_L04_00498938(moby, D_00222550, 2, 0x14, 1);
        }
        moby->pitch += 0.0029088822f;
        moby->roll += 0.0029088822f;
        moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3C23D70B));
        *(s32 *)(data + 0x2F0) = 0;
        qzero(data + 0x250);
    }
    func_L04_0049D2F8(moby);
    func_L04_00498088(moby);
    func_L04_0049CCE8(moby);
    func_L04_0049D108(moby);
    func_L04_0049D5D8(moby);
    func_L04_0049CB00(vars, 0);
    func_L04_0049CB00(vars, 1);
    func_L04_0049CBF0(vars, 2);
    func_L04_0049CBF0(vars, 3);
    func_L01_006B1D68(data, moby, 5, D_L04_003A4640);
}
