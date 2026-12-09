/* NTSC-U: SIZE ours 356 / disc 352.
 * Computing the slot-array bases after the first-slot test improves aligned
 * instruction order. The spills, vector lookup, and loop schedule still differ.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00747638 nonmatching/l00_multiplayer_menu/func_L00_00747638.c --diff
 */
#include "common.h"
#include "vu0.h"

extern u8 D_1EE600[];
extern vu0_q *D_00221284;
extern s32 func_L00_00747860(u8 *, s32);
extern void func_L00_00717CC8(s32, s32, s32, f32, f32, f32);

/* Fills vacant local slots with eligible menu records and their positions. */
void func_L00_00747638(u8 *menu) {
    s32 *slots;
    s32 *first;
    s32 *second;
    u32 i;
    if (~*(s32 *)(menu + 0x264) == 0 && *(s32 *)(D_1EE600 + 0x19C) == 6) {
        *(s32 *)(menu + 0x264) = 0;
    }
    slots = (s32 *)(menu + 0x264);
    first = (s32 *)(menu + 0x274);
    second = (s32 *)(menu + 0x284);
    for (i = 1; i < 4; i++) {
        if (~slots[i] == 0) {
            s32 j;
            u8 *record = D_1EE600 + 0x768;
            for (j = 1; j < 8; j++, record += 0x5C0) {
                if (func_L00_00747860(menu, j) == 0 && (*(s32 *)record & 0x80) != 0) {
                    vu0_q position;
                    slots[i] = j;
                    position = D_00221284[i];
                    func_L00_00717CC8(i, first[i], second[i], vec_x(position), vec_y(position), vec_z(position));
                }
            }
        }
    }
}
