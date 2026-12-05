/* PAL SCES_532.85 near miss.
 * BYTES 9/52 (4 words differ). Copies the eight-byte HTTPS name list and passes it to the common dispatcher.
 * Address formation differs.
 * The PAL descriptor starts at 0016E3F8. The call relocation to func_01F07094 matches. Retail materializes
 * the address separately for ldl at descriptor+7 and ldr at descriptor+0. The candidate uses one shared base,
 * so the position-based checker compares that base against the retail ldl displacement. Both retail
 * references confirm the named descriptor.
 * Run python3 tools/check_func.py --version pal func_01EE5234
 * nonmatching/pal/net/func_01EE5234.c --diff.
 */
#include "common.h"

typedef struct {
    const u8 *name;
    const u8 *end;
} __attribute__((packed)) DispatchKey;

extern const DispatchKey D_0016E3F8__pal;
extern void func_01F07094(s32 arg0, s32 arg1);

void func_01EE5234(s32 object)
{
    DispatchKey key = D_0016E3F8__pal;

    func_01F07094(object, (s32)&key);
}
