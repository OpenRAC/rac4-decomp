/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"

typedef struct Type1 {
    struct Type1 *f0;
    struct Type1 *f4;
    s32 f8;
    s32 fC;
    u64 f10;
    u64 f18;
    u64 f20;
    u64 (*f28)(s32, u64, u64, void *, void *);
    void *f2C;
    void *f30;
} Type1;

typedef struct {
    u64 f0;
    s32 f8;
    s32 fC;
    volatile s32 f10; /* volatile: this interrupt handler counts it down */
    Type1 *f14;
    Type1 *f18;
    s32 f1C;
} Type2;

extern Type2 D_00165D28;
extern void func_0012DC10(s32);
extern void func_0012DE28(u64);
extern void *func_0012DFB8(Type1 *);
extern Type1 *func_0012E040(Type1 *);

/* How often the 16-bit hardware count ran over; interrupts change it. */
static __inline__ u64 overflows(void) {
    volatile u64 *count = &D_00165D28.f0; /* volatile: the timer interrupt counts it up */
    return *count;
}

/* The full time: the overflows above the hardware count, in units of the undivided clock. */
static __inline__ u64 ticks(void) {
    u32 count = *(volatile u32 *)0x10001000;
    u32 mode = *(volatile u32 *)0x10001010;

    if (mode & 0x800) {
        D_00165D28.f0 = overflows() + 1;
        func_0012DC10(mode & 0xFFFFFBFF);
        count = *(volatile u32 *)0x10001000;
    }
    return ((overflows() << 16) | count) << ((mode & 3) << 2);
}

/* Timer interrupt: runs every alarm that is due and puts the periodic ones back in the queue. */
s32 func_0012E078(s32 cause, void *arg, void *address) {
    Type1 *alarm;
    Type1 *next;
    u64 due;
    u64 now;
    u64 again;

    if (*(volatile u32 *)0x10001010 & 0x400) {
        alarm = D_00165D28.f18;
        while (alarm != 0) {
            due = alarm->f20 + alarm->f10 - alarm->f18;
            now = ticks();
            if (now < due) {
                break;
            }
            next = func_0012E040(alarm);
            now = now + alarm->f18 - alarm->f10;
            D_00165D28.f1C = ((u32)alarm << 4) | alarm->f8;
            CpuUseGp(&alarm->f2C);
            again = alarm->f28(((u32)alarm << 4) | alarm->f8, alarm->f20, now, alarm->f30, address);
            if (again == 0) {
                alarm->fC &= 0xFFFFFFFD;
            } else if (again == -1) {
                alarm->f8 = 0;
                alarm->fC = 0;
                alarm->f0 = D_00165D28.f14;
                D_00165D28.f14 = alarm;
                D_00165D28.f10--;
            } else {
                if (again < 0x3999) {
                    again = 0x3999;
                }
                alarm->f20 += again;
                func_0012DFB8(alarm);
            }
            alarm = next;
        }
    }
    D_00165D28.f1C = -1;
    func_0012DE28(ticks());
    ticks();
    CpuSync();
    CpuEnableInt();
    return 0;
}
