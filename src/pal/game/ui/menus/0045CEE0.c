#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char *f0;
    char *f4;
} Type1;

Type1 D_002213A0 = {0};
s32 D_002213A8 = 0;
extern char D_0021EF38[];
extern s64 D_0021EF40[];
extern char D_001718B0[];
extern void func_001579F0(char *);
extern void system_shutdown_and_exec(s32, s32, s32);

// Registers (once) the option D_002213A0 = { local buffer, D_0021EF38 }, copies
// the 6-byte prefix D_0021EF40 into the buffer, fills the rest with
// func_001579F0 and hands the option to `system_shutdown_and_exec`.
void func_0045CEE0(void) {
    s64 buf[4];
    Type1 t;

    if (D_002213A8 == 0) {
        t.f0 = (char *)buf;
        t.f4 = D_0021EF38;
        D_002213A8 = 1;
        D_002213A0 = t;
    }
    __builtin_memcpy(buf, D_0021EF40, 6);
    func_001579F0((char *)buf + 5);
    system_shutdown_and_exec((s32)D_001718B0, 2, (s32)&D_002213A0);
}
