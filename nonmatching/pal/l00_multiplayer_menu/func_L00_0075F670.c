/* PAL SCES_532.85 near miss. BYTES 49/316 (20 words differ).
 * First differing words at +0x8, +0xC, +0x10, +0x14.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0075F670 nonmatching/pal/l00_multiplayer_menu/func_L00_0075F670.c --diff
 */
#include "common.h"
extern u8 *D_0021E070[];
extern u8 *D_L00_00220DD4;
extern int D_L00_003B1738[];
extern u8 *D_L00_002234A4;
extern u8 *D_002234A4[];
extern char *func_0045E850(int);
extern void func_L00_0071DD50(void);
extern int func_L00_0071D890(u8 *, char *, char *, int, void (*)(void), int, int, f32);
extern void func_L00_007609A0(u8 *, int);
void func_L00_0075F670(u8 *p) {
    u8 *obj = D_0021E070[0];
    u8 *m = D_L00_00220DD4;
    int id, current, result;
    int same;
    int match;
    if (obj && obj[0x10E] >= 7)
        return;
    id = D_L00_003B1738[0];
    if (~id) {
        current = **(int **)(D_002234A4[0] + 0x34);
        if (current == -1)
            same = 0;
        else {
            match = current == id;
            same = match;
        }
        if (!(same & 255)) {
            result = func_L00_0071D890(m, func_0045E850(0x30FD), func_0045E850(0x30FE), 3, func_L00_0071DD50,
                                       0, 0, 0.6f);
            goto done;
        }
    }
    if (p[0x298] && (*(u8 **)(D_L00_002234A4 + 0x3C))[0x30])
        result = func_L00_0071D890(m, func_0045E850(0x30FF), func_0045E850(0x3638), 3, func_L00_0071DD50, 0,
                                   0, 0.6f);
    else
        result = func_L00_0071D890(m, func_0045E850(0x30FF), func_0045E850(0x1643), 3, func_L00_0071DD50, 0,
                                   0, 0.6f);
done:
    if (result == 1)
        func_L00_007609A0(p, 0);
}
