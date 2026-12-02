/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 7/152 (7 words differ). The RPC client and retry counter use opposite saved registers. The four PAL
 * bodies are byte-identical and all eight call relocations match.
 * Code compiled from this existing archive is identical to the new typed draft. The copies start at L00
 * 005114F0 and 0055CD40, main 003F9088 and frontbin 003F8E08. Binds up to 1000 times, waiting 10000
 * microseconds between attempts. A successful bind with server set returns zero.
 * Run python3 tools/check_func.py --version pal func_L00_005114F0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005114F0.c --diff.
 */
#include "common.h"

typedef struct {
    u8 pad[0x24];
    void *server;
} Type1;
extern s32 func_0012A538(Type1 *, s32, s32);
extern s32 func_00127A08(s32);

s32 func_L00_005114F0(Type1 *client, s32 id, s32 mode)
{
    s32 i = 0;
    s32 ret;

    while (1) {
        i++;
        if (i > 1000) {
            ret = -1;
            break;
        }
        if (func_0012A538(client, id, mode) >= 0 && client->server != NULL) {
            ret = 0;
            break;
        }
        if (func_00127A08(10000) < 0) {
            ret = -1;
            break;
        }
    }
    return ret;
}
