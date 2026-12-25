/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0xA4];
    s32 fA4;
    s32 fA8;
    s32 fAC;
    char _pB0[0x3018];
    s32 f30C8;
    s32 f30CC;
    char _p30D0[0x4];
    s32 f30D4;
    s32 f30D8;
    char _p30DC[0x5C];
    s32 f3138;
    s32 f313C;
};

void libc_memset(void *, s32, s32);
void func_01EEFE08();

/* Resets the web interface manager's state and re-enables it. */
void func_01EEE0BC(WebManager *manager) {
    manager->f30CC = 1;
    manager->fA8 = 0;
    manager->fA4 = 0;
    manager->fAC = 0;
    manager->f30D4 = 0;
    manager->f30D8 = 0;
    manager->f30C8 = 0;
    func_01EEFE08();
    manager->f30CC = 1;
    libc_memset((void *)((u8 *)manager + 0x2C), 0, 0x4C);
    manager->f3138 = 0xFF;
    manager->f313C = 0xFFFF;
}
