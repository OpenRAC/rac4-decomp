/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u64 timer_system_state;
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);

/* The time in 147456000 ticks a second: the 16-bit count of timer 0 below its overflows (`timer_system_state`), with an overflow
 * that no interrupt has counted yet added in. `get_timer_system_time` is the same routine as a function of its own.
 * FAKEMATCH: asm body: hand-written in the original and expanded here: the compiler never emits lwu for a zero-extending
 * read, nor daddiu beside it in $8 to $10 while lower registers are free. */
static __inline__ long timer_ticks_unlocked(void) {
    long ticks;

    __asm__(
        ".set noreorder\n"
        "lui $3, 0x1000\n"
        "lui $4, %%hi(D_00165D28)\n"
        "ori $3, $3, 0x1000\n"
        "lwu %0, 0x0($3)\n"
        "lw $8, 0x10($3)\n"
        "ld $10, %%lo(D_00165D28)($4)\n"
        "andi $9, $8, 0x800\n"
        "beqz $9, 1f\n"
        "addiu $9, $0, 0x2\n"
        "lwu %0, 0x0($3)\n"
        "daddiu $10, $10, 0x1\n"
        "1:\n"
        "andi $8, $8, 0x3\n"
        "dsll $10, $10, 16\n"
        "movz $9, $0, $8\n"
        "or %0, %0, $10\n"
        "dsllv $9, $9, $8\n"
        "dsllv %0, %0, $9\n"
        ".set reorder\n"
        : "=r"(ticks) : : "$3", "$4", "$8", "$9", "$10");
    return ticks;
}

/* The time in 147456000 ticks a second, read with interrupts off. */
long timer_get_ticks(void) {
    s32 on = disable_interrupts();
    long ticks = timer_ticks_unlocked();

    if (on) {
        enable_interrupts();
    }
    return ticks;
}
