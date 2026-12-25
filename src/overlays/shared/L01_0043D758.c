#include "common.h"
#include "names/level_01.h"
extern u8 draw_camera;
extern u8 D_003A6458[];
extern void func_004512D0(u8 *, void *, s32, u8 *, s32);
typedef struct { s32 a; s32 b; u8 d; s32 c; u8 pad[0x30]; } E;
/* Prepares two records with func_004512D0, then fills each with the next pair of words from the
   two arrays and clears two of its fields. */
void func_L01_0043D758(E *entries, s32 *x, s32 *y) {
    s32 i;
    func_004512D0(&draw_camera, entries, 2, D_003A6458, 1);
    for (i = 1; i >= 0; i--) {
        entries->d = 0;
        entries->c = 0;
        entries->a = *x++;
        entries->b = *y++;
        entries++;
    }
}
