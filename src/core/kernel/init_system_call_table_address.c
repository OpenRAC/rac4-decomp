/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00124A80 (NTSC-U func_00124A80, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern u32 D_00164DA0[4];
extern u32 D_00164D98;
extern void func_0012D680(u32, u32);
extern u32 func_0012D568(u32, u32, void *);
extern void kFindAddress(void);
extern void func_0012D4F0(void);

/* Finds the address of the kernel's system call table: installs two helper calls, scans kernel
   memory for references to each until both point at the same base, and stores it. */
void InitSystemCallTableAddress(void) {
    u32 match_a;
    u32 match_b;
    u32 base_a;
    u32 base_b;

    func_0012D680(D_00164DA0[0], D_00164DA0[1]);
    func_0012D680(D_00164DA0[2], D_00164DA0[3]);
    match_a = func_0012D568(0x80000000, 0x80080000, kFindAddress);
    match_b = func_0012D568(0x80000000, 0x80080000, func_0012D4F0);
    base_a = match_a - 0x20C;
    base_b = match_b - 0x168;
    while (base_a != base_b) {
        if (base_a < base_b) {
            match_a = func_0012D568(match_a + 4, 0x80080000, kFindAddress);
            base_a = match_a - 0x20C;
        } else {
            match_b = func_0012D568(match_b + 4, 0x80080000, func_0012D4F0);
            base_b = match_b - 0x168;
        }
    }
    D_00164D98 = base_a;
}
