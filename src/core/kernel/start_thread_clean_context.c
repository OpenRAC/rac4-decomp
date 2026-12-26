/* cflags: @ee29 -O2 -G0 */
/* C adapted from the rac3 decomp, src/boot_elf/core/11FD40.c. */
#include "common.h"
#include "names/core.h"


typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stackSize;
    s32 pad[8];
} ThreadInfo_11FD40;

extern s32 interrupts_are_disabled(void);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 refer_thread_status(s32, ThreadInfo_11FD40 *);
extern s32 start_thread(s32, s32);

/* Starts a dormant thread with a freshly cleared saved register context and the given argument.
   Returns -1 if called from an interrupt, with interrupts already disabled, or if the thread is
   not dormant. */
s32 start_thread_clean_context(s32 tid, s32 arg) {
    ThreadInfo_11FD40 info;
    s32 result;
    u8 *context;

    if (interrupts_are_disabled() != 0) {
        return -1;
    }
    if (disable_interrupts() == 0) {
        return -1;
    }
    result = refer_thread_status(tid, &info);
    if (result < 0) {
        enable_interrupts();
        return result;
    }
    if (info.status != 0x10) {
        enable_interrupts();
        return -1;
    }
    context = info.stack + info.stackSize - 0x2A0;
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
        : : "r"(context), "r"(arg) : "$8", "memory");
    enable_interrupts();
    return start_thread(tid, arg);
}
