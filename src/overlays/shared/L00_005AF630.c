#include "common.h"
#include "names/level_00.h"

extern void func_L00_00595EA8(s32, s32 *);
extern void func_L00_00595F48(s32, s32, s32, s32);
extern void func_L00_005AEA40(s32);
extern void func_L00_005AECE8(s32);
extern void func_L00_005C4BB0(s32);
extern s32 func_L00_005C5570(void);
extern void func_L00_005C5808(void);
extern void func_L00_005AF608(void);
extern s32 D_00222188;
extern s32 split_screen_layout;
extern void *D_002221F8[];
extern s16 D_0023EADE[];

/* When func_L00_005C5570 returns 1, either runs func_L00_005AECE8 or, with `split_screen_layout` set,
   installs func_L00_005AF608 as both callbacks when needed and runs two passes between buffer
   pairs; always ends with func_L00_005C5808. */
void func_L00_005AF630(void) {
    s32 buffers[2];

    if (func_L00_005C5570() == 1) {
        func_L00_005C4BB0(0);
        D_00222188 = 0x100FF;
        if (split_screen_layout == 0) {
            func_L00_005AECE8(0);
        } else {
            func_L00_00595EA8(2, buffers);
            if (D_0023EADE[0] == 0) {
                D_002221F8[0] = func_L00_005AF608;
                D_002221F8[1] = func_L00_005AF608;
            }
            func_L00_00595F48(buffers[0], buffers[0] + 1, 1, 0);
            func_L00_00595F48(buffers[1], buffers[1] + 1, 0, 1);
            func_L00_005AEA40(0);
        }
    }
    func_L00_005C5808();
}
