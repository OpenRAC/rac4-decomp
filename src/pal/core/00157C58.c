#include "common.h"
#include "names/pal/core.h"

extern void func_0012EEE0(void);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern void func_00157B30(char *);
extern void func_0045D380(void);
extern void func_00438470(void);
extern s32 func_001579A0(void);
extern void func_00126E20(s32);
extern char D_0021DD18[];
extern char D_0021DD20[];
extern char D_0021DD28[];
extern u8 D_0021DEF1;
extern s32 D_0021DF08__pal;
extern s32 D_0021DD08;
s32 D_0021DD04 = 0;

/* Program entry: count and handle the arguments (a path prefix and two switches), start up,
 * then run the first program and each one it names next, for ever. */
void func_00157C58__pal(s32 argc, char **argv) {
    void (*run)(void);

    func_0012EEE0();
    D_0021DEF1 = 0;
    if (argc > 0) {
        do {
            if (libc_strncmp(*argv, D_0021DD18, 5) == 0) {
                func_00157B30(*argv + 5);
                D_0021DEF1++;
            } else if (libc_strcmp(*argv, D_0021DD20) == 0) {
                D_0021DF08__pal = 2;
                D_0021DD08 = 1;
                D_0021DEF1++;
            } else if (libc_strcmp(*argv, D_0021DD28) == 0) {
                D_0021DD04 = 1;
                D_0021DEF1++;
            }
            argv++;
        } while (--argc != 0);
    }
    func_0045D380();
    run = func_00438470;
    for (;;) {
        run();
        run = (void (*)(void))func_001579A0();
        func_00126E20(0);
        func_00126E20(2);
    }
}
