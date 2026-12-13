/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef void (*Callback)(s32, s32);
extern s32 D_00169CD4;
extern s16 D_00169D58;
extern s32 func_01ED5B38(void);
extern s32 func_01ED5B48(void);
extern void func_01ED8338(void);
void func_01ED5A90__pal(s32 *p) {
    if (p[1] == 1) {
        D_00169CD4 = p[0];
        if (D_00169D58 == 1)
            func_01ED8338();
    } else {
        D_00169CD4 = p[0];
    }
    if (func_01ED5B38()) {
        s32 data = func_01ED5B48();
        ((Callback)func_01ED5B38())(D_00169CD4, data);
    }
}
