/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125130 (NTSC-U func_00125130, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct Type1 {
    struct Type1 *f0;
    u8 pad4[0x40 - 4];
} Type1;
typedef struct {
    u64 f0;
    int id;
    int fC;
    int f10;
    Type1 *f14;
} Type2;
extern Type2 timer_system_state;
extern Type1 timer_counter_pool[];
extern s32 libc_memset();
extern void func_0012E8C8(void);
extern int func_00126890(int var1, void *var2, int f0, void *arg);
extern int func_00127668(int var1);
extern void set_timer2_count(int n);
extern void func_0012DC10(int n);
extern void set_timer2_compare(int n);
extern int func_0012E078();
int disable_interrupts(void);
int enable_interrupts(void);

/* Initializes the software timer system: builds the free list of 128 counters, installs the
   timer 2 interrupt handler and configures timer 2 with the given clock bits. Returns 0 or an
   error code. */
int init_timer_system(int clock_mode)
{
    int i;
    int handler_id;
    int interrupts_were_on;
    u32 mode;

    if (timer_system_state.id >= 0) {
        return 0x80008001;
    }
    timer_system_state.f0 = 0;
    timer_system_state.f10 = 0;
    libc_memset(timer_counter_pool, 0, 0x2000);
    timer_system_state.f14 = timer_counter_pool;
    for (i = 0x7F; i >= 0; i--) {
        timer_counter_pool[i].f0 = &timer_counter_pool[i + 1];
    }
    timer_counter_pool[0x7F].f0 = 0;
    func_0012E8C8();
    handler_id = func_00126890(0xB, func_0012E078, 0, 0);
    if (handler_id < 0) {
        return 0x80009021;
    }
    timer_system_state.id = handler_id;
    interrupts_were_on = disable_interrupts();
    mode = *(volatile u32 *)0x10001010;
    mode = (mode & ~3) | clock_mode;
    mode |= 0x300;
    if (!(mode & 0x80)) {
        set_timer2_count(0);
        mode |= 0xC80;
        set_timer2_compare(0xFFFF);
    }
    func_0012DC10(mode);
    func_00127668(0xB);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return 0;
}
