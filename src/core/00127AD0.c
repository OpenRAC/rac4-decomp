/* cflags: @ee29 -O2 -G0 */
/* C adapted from the rac3 decomp, src/boot_elf/core/11FD40.c. */
#include "common.h"


typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stackSize;
    s32 pad[8];
} ThreadInfo_11FD40;

extern s32 func_001275F0(void);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);
extern s32 func_00126AA0(s32, ThreadInfo_11FD40 *);
extern s32 func_001269C0(s32, s32);

s32 func_00127AD0(s32 tid, s32 arg) {
    ThreadInfo_11FD40 info;
    s32 r;
    u8 *p;

    if (func_001275F0() != 0) {
        return -1;
    }
    if (func_0012D420() == 0) {
        return -1;
    }
    r = func_00126AA0(tid, &info);
    if (r < 0) {
        func_0012D470();
        return r;
    }
    if (info.status != 0x10) {
        func_0012D470();
        return -1;
    }
    p = info.stack + info.stackSize - 0x2A0;
    __asm__ __volatile__(
        "sq $0, 0x0(%0)\n"
        "sq $0, 0x10(%0)\n"
        "sq $0, 0x20(%0)\n"
        "sq $0, 0x30(%0)\n"
        "sq $0, 0x40(%0)\n"
        "sq $0, 0x50(%0)\n"
        "sq $0, 0x60(%0)\n"
        "sq $0, 0x70(%0)\n"
        "sq $0, 0x80(%0)\n"
        "sq $0, 0x90(%0)\n"
        "sq $0, 0xA0(%0)\n"
        "sq $0, 0xB0(%0)\n"
        "sq $0, 0xC0(%0)\n"
        "sq $0, 0xD0(%0)\n"
        "sq $0, 0xE0(%0)\n"
        "sq $0, 0xF0(%0)\n"
        "sq $0, 0x100(%0)\n"
        "sq $0, 0x110(%0)\n"
        "sq $0, 0x120(%0)\n"
        "sq $0, 0x130(%0)\n"
        "sq $0, 0x140(%0)\n"
        "sq $0, 0x150(%0)\n"
        "sq $0, 0x160(%0)\n"
        "sq $0, 0x170(%0)\n"
        "sq $0, 0x180(%0)\n"
        "sq $0, 0x190(%0)\n"
        "sq $0, 0x1A0(%0)\n"
        "sq $0, 0x1B0(%0)\n"
        "sq $0, 0x200(%0)\n"
        "sq $0, 0x210(%0)\n"
        "sq $0, 0x220(%0)\n"
        "sq $0, 0x230(%0)\n"
        "sq $0, 0x240(%0)\n"
        "sq $0, 0x250(%0)\n"
        "sq $0, 0x260(%0)\n"
        "sq $0, 0x270(%0)\n"
        "sll $8, %1, 0\n"
        "sd $8, 0x40(%0)\n"
        "lw $8, 0x1C0(%0)\n"
        "sd $8, 0x1C0(%0)\n"
        "sd $0, 0x1C8(%0)\n"
        "lw $8, 0x1D0(%0)\n"
        "sd $8, 0x1D0(%0)\n"
        "sd $0, 0x1D8(%0)\n"
        "lw $8, 0x1E0(%0)\n"
        "sd $8, 0x1E0(%0)\n"
        "sd $0, 0x1E8(%0)\n"
        "lw $8, 0x1F0(%0)\n"
        "sd $8, 0x1F0(%0)\n"
        "sd $0, 0x1F8(%0)\n"
        : : "r"(p), "r"(arg) : "$8", "memory");
    func_0012D470();
    return func_001269C0(tid, arg);
}
