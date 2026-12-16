/* PAL SCES_532.85 near miss. BYTES 31/276 (15 words differ).
 * First differing words at +0x30, +0x78, +0xA4, +0xB4.
 * Review the data layout.
 * Reproduce with python3 tools/check_func.py --version pal func_00157C58 nonmatching/pal/core/func_00157C58.c --diff
 */
#include "common.h"
extern void func_0012EEE0(void);
extern int func_0011AE00(const char *, const char *, int);
extern int func_0011A8A0(const char *, const char *);
extern void func_00157B30(char *);
extern void func_0045D380(void);
extern void func_00438470(void);
extern s32 func_001579A0(void);
extern void func_00126E20(int);
extern char D_0021DD18[], D_0021DD20[], D_0021DD28[];
extern u8 D_0021DEF1;
extern int D_0021DF08, D_0021DD08, D_0021DD04;

int func_00157C58(int count, char **args) {
    void (*run)(void);
    func_0012EEE0();
    D_0021DEF1 = 0;
    if (count > 0)
        do {
            if (!func_0011AE00(*args, D_0021DD18, 5)) {
                func_00157B30(*args + 5);
                D_0021DEF1++;
            } else if (!func_0011A8A0(*args, D_0021DD20)) {
                D_0021DF08 = 2;
                D_0021DD08 = 1;
                D_0021DEF1++;
            } else if (!func_0011A8A0(*args, D_0021DD28)) {
                D_0021DD04 = 1;
                D_0021DEF1++;
            }
            args++;
            count--;
        } while (count != 0);
    func_0045D380();
    run = func_00438470;
    for (;;) {
        run();
        run = (void (*)(void))func_001579A0();
        func_00126E20(0);
        func_00126E20(2);
    }
}
