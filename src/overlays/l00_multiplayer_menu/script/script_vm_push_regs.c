/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    char pad[0x30];
    s32 f30;
    s32 f34;
    s64 *f38;
} Type1;
extern void *func_004FAD00(void *, s32, s32);

/* Pushes the registers named by the flagged operands, last first, onto the VM value stack,
   growing it if needed. Returns 0 or 3. */
s32 script_vm_push_regs(Type1 *vm, s32 *operands, s32 count) {
    void *p;
    s64 *dst;
    s32 i;
    s32 n;
    s64 v;

    if (vm->f30 + count >= vm->f34) {
        n = vm->f34 * 8;
        p = func_004FAD00(vm->f38, n | 6, n);
        if (p == NULL) {
            return 3;
        }
        vm->f38 = p;
        vm->f34 += 6;
    }
    for (i = count - 1; i >= 0; i--) {
        if (operands[i] & 0x80) {
            dst = (s64 *)((vm->f30++ << 3) + (u32)vm->f38);
            if (operands[i] & 0x80) {
                v = ((s64 *)vm)[(operands[i] & 0xF) + 9];
            } else {
                v = operands[i];
            }
            *dst = v;
        }
    }
    return 0;
}
