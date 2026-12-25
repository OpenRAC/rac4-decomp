/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern char D_0019CAD0[];
extern void assert_fail(const char *, s32);

/* Draw method: passes the widget's position, size, colors and value to the renderer, including
   its four extra words only if any is non-zero. */
void func_01EF62AC(u8 *widget) {
    void **renderer;
    u8 *vt;
    s32 a1;
    s32 a2;
    s32 a3;
    s32 t0;
    s32 t1;
    s32 t3;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f15;
    f32 f16;

    renderer = *(void ***)(*(u8 **)(widget + 0x80));
    if (renderer == NULL) {
        assert_fail(D_0019CAD0, 0x63);
    }
    if (*(s32 *)widget == 0) {
        assert_fail(D_0019CAD0, 0x64);
    }
    vt = *(u8 **)renderer;
    a1 = *(s32 *)(widget + 4);
    f12 = *(f32 *)(widget + 0x18);
    f13 = *(f32 *)(widget + 0x1C);
    f14 = *(f32 *)(widget + 0x24);
    f15 = *(f32 *)(widget + 0x28);
    a2 = *(s32 *)(widget + 0x2C);
    a3 = *(s32 *)(widget + 0x30);
    t0 = *(s32 *)(widget + 0xB8);
    t1 = *(s32 *)(widget + 0xBC);
    f16 = *(f32 *)(widget + 0xB4);
    t3 = *(s32 *)(widget + 0xA0);
    if (*(s32 *)(widget + 0xC0) != 0 || *(s32 *)(widget + 0xC4) != 0 || *(s32 *)(widget + 0xC8) != 0 || *(s32 *)(widget + 0xCC) != 0) {
        (*(void (**)(void **, s32, s32, s32, s32, s32, void *, s32, f32, f32, f32, f32, f32))(vt + 0x44))(renderer, a1, a2, a3, t0, t1, widget + 0xC0, t3, f12, f13, f14, f15, f16);
    } else {
        (*(void (**)(void **, s32, s32, s32, s32, s32, void *, s32, f32, f32, f32, f32, f32))(vt + 0x44))(renderer, a1, a2, a3, t0, t1, NULL, t3, f12, f13, f14, f15, f16);
    }
}
