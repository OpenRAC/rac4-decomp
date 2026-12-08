/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-strength-reduce */
/* PAL SCES_532.85 near draft.
 * SIZE ours 236 / disc 224.
 * The void destructor gives the retail final sibling jump. The compiler still saves another
 * register and holds the derived record address across free. Requires a live object and
 * initialized allocation fields. The vtable at PAL 0x00170FB0 has a provisional canonical
 * spelling.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01F084C8 nonmatching/pal/net/func_01F084C8.c --diff
 */
#include "net_allocator.h"

typedef struct NetClient NetClient;
typedef struct NetSubobject NetSubobject;

extern char D_00170F30[];
extern void func_01F08888(s32);
extern s32 func_01EEE13C(void);
extern void func_01EF0B14(s32, s32);
extern void func_01EE9E54(NetSubobject *, s32);
extern s32 func_01F08498(s32);

void func_01F084C8(NetClient *client, s32 flags)
{
    u8 *bytes = (u8 *)client;
    s32 offset = 0x8B90u;
    s32 remaining = 1;

    *(char **)bytes = D_00170F30;
    func_01F08888((s32)client);
    do {
        s32 *allocation = (s32 *)(bytes + 8 + offset);
        remaining--;
        if (*allocation != 0) {
            s32 allocator = func_01EEE13C();
            func_01EF0550(allocator, *allocation);
            *allocation = 0;
            *(s32 *)(bytes + offset) = 0;
        }
        offset += 0x18;
    } while (remaining >= 0);
    func_01EF0B14((s32)(bytes + 0x8BC4), 2);
    func_01EE9E54((NetSubobject *)(bytes + 0xB8), 2);
    if (flags & 1) {
        func_01F08498((s32)client);
    }
}
