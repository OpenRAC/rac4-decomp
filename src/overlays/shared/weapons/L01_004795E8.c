#include "common.h"
#include "names/levels.h"

extern s32 D_003A9C18[];
extern s32 D_222B28;
extern void trail_draw(void *arg0, void *arg1);

// Set the setup fields at D_003A9C18 and call `trail_draw` for the object's linked data.
void func_L01_004795E8(u8 *object) {
    s32 t;
    u8 *a1;

    if (object == 0) {
        return;
    }
    t = object[0x20];
    if (t == 0xFE) {
        return;
    }
    if (t == 0xFD) {
        return;
    }
    a1 = *(u8 **)(object + 0xAC);
    if (a1 == 0) {
        return;
    }
    D_003A9C18[4] = 0xF05040;
    D_003A9C18[15] = 0x40807870;
    D_003A9C18[6] = 0x585450;
    trail_draw(&D_222B28, a1 + 0x2B0);
}
