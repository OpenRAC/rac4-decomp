#include "common.h"
#include "names/core.h"

extern void func_0012EEE0(void);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern void func_00157B30(char *);
extern void func_0045CB88(void);
extern void func_00437EB0(void);
extern s32 func_001579A0(void);
extern void func_00126E20(s32);
extern char D_0021DC90[];
extern char D_0021DC98[];
extern char D_0021DCA0[];
extern u8 D_0021DE69;
extern s32 D_0021DE80;
s32 D_0021DC84 = 0;

/* Program entry: count and handle the arguments (a path prefix and two switches), start up,
 * then run the first program and each one it names next, for ever. */
void func_00157C58(s32 argc, char **argv) {
    void (*run)(void);

    func_0012EEE0();
    D_0021DE69 = 0;
    if (argc > 0) {
        do {
            if (libc_strncmp(*argv, D_0021DC90, 5) == 0) {
                func_00157B30(*argv + 5);
                D_0021DE69++;
            } else if (libc_strcmp(*argv, D_0021DC98) == 0) {
                D_0021DE80 = 2;
                D_0021DE69++;
            } else if (libc_strcmp(*argv, D_0021DCA0) == 0) {
                D_0021DC84 = 1;
                D_0021DE69++;
            }
            argv++;
        } while (--argc != 0);
    }
    func_0045CB88();
    run = func_00437EB0;
    for (;;) {
        run();
        run = (void (*)(void))func_001579A0();
        func_00126E20(0);
        func_00126E20(2);
    }
}
