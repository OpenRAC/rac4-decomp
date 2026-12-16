/* cflags: @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x150];
    s16 unk150;
    s16 unk152;
} Display_46CF50;

extern Display_46CF50 D_00206A40;

extern f32 func_00591C90(f32);
extern void func_0054B628(s32, s32, s32, s32, unsigned long);
extern void func_0046CE80(u8 *);

void func_L01_0046CF50(u8 *arg0) {
    u8 *v1 = *(u8 **)(arg0 + 0xAC);
    u8 *v0 = *(u8 **)(v1 + 0x18);

    if (v0 == NULL || v0[0x20] == 0xFE || v0[0x20] == 0xFD || *(s32 *)(v1 + 0x1C) == 0) {
        s32 f = *(s32 *)(v1 + 0x4);
        if (f >= 0x6A) {
            f32 x = (f32)(f - 0x69)
/ 15.0f;
            f32 t = func_00591C90(x);
            s32 c = t * 128.0f;
            c = (c << 24) | 0xFFFFFF;
            func_0054B628(0, D_00206A40.unk152, 0, D_00206A40.unk150, c);
        }
    }
    func_0046CE80(arg0);
}
