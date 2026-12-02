/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 9/52 (4 words differ). Copies the eight-byte HTTP name list and passes it to the common dispatcher.
 * Address formation differs.
 * The PAL descriptor starts at 0016E420. The call relocation to func_01F07094 matches. Retail materializes
 * the address separately for ldl at descriptor+7 and ldr at descriptor+0. The candidate uses one shared base,
 * so the position-based checker compares that base against the retail ldl displacement. Both retail
 * references confirm the named descriptor.
 * Run python3 tools/check_func.py --version pal func_01EE9F28
 * nonmatching/pal/net/func_01EE9F28.c --diff.
 */
#include "common.h"

typedef struct {
    const char *name;
    const char *terminator;
} __attribute__((packed)) NetworkServiceNames;

extern const NetworkServiceNames D_0016E420;
extern void func_01F07094(s32 type, s32 names);
void func_01EE9F28(s32 type)
{
    NetworkServiceNames names = D_0016E420;

    func_01F07094(type, (s32)&names);
}
