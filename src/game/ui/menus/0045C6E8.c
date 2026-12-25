#include "common.h"
#include "names/game.h"

typedef struct {
    char *f0;
    char *f4;
} Type1;

Type1 D_002212A0 = {0};
s32 D_002212A8 = 0;
extern char D_0021EEB8[];
extern s64 D_0021EEC0[];
extern char D_00171830[];
extern void func_001579F0(char *);
extern void system_shutdown_and_exec(s32, s32, s32);

// Registers (once) the option D_002212A0 = { local buffer, D_0021EEB8 }, copies
// the 6-byte prefix D_0021EEC0 into the buffer, fills the rest with
// func_001579F0 and hands the option to `system_shutdown_and_exec`.
void func_0045C6E8(void) {
    s64 buf[4];
    Type1 t;

    if (D_002212A8 == 0) {
        t.f0 = (char *)buf;
        t.f4 = D_0021EEB8;
        D_002212A8 = 1;
        D_002212A0 = t;
    }
    __builtin_memcpy(buf, D_0021EEC0, 6);
    func_001579F0((char *)buf + 5);
    system_shutdown_and_exec((s32)D_00171830, 2, (s32)&D_002212A0);
}
