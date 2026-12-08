/* cflags: -fno-strength-reduce */
/* PAL SCES_532.85 near draft.
 * SIZE ours 148 / disc 144.
 * This draft passes the original zero flag to 01EEA034, which reads that second argument in
 * PAL. The compiler explicitly zeroes a1 and uses an offset load rather than retaining the
 * original register and preformed field base. Requires a live object and its two allocation
 * records.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01F087F8__pal nonmatching/pal/net/func_01F087F8.c --diff
 */
#include "net_allocator.h"

extern void func_01EEA034(s32, s32);
extern s32 func_01EEE13C(void);
extern void func_01F088BC(void *, s32);

void func_01F087F8__pal(s32 object, s32 flag)
{
    s32 offset;
    s32 remaining;
    s32 *word;
    if (flag == 0) {
        offset = 0x8B90;
        func_01EEA034(object + 0xB8, flag);
        remaining = 1;
        func_01F088BC((void *)object, 0);
        do {
            word = (s32 *)((u8 *)object + offset + 8);
            offset += 0x18;
            if (*word != 0) {
                s32 allocator = func_01EEE13C();
                func_01EF0550(allocator, *word);
                *word = 0;
            }
            remaining--;
        } while (remaining >= 0);
    }
}
