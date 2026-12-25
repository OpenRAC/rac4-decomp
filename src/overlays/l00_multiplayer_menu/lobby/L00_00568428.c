/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/net.h"
/* Ported from rac3-decomp's func_L39_0051A3B8 (src/levels/39_multiplayer_menu/L39_0051A3B8.c, GPL-3.0), the same code in both games. */

typedef struct NetContext { char pad[0x14]; char f14[0x40]; s32 f54; } NetContext;
extern NetContext *net_context_get_mp(s32);
extern void net_unlock_mp(void);
extern void net_rpc_command_fifteen(void *, s32, s32, s32);
extern s32 func_L00_00566950(void);
extern s32 net_return_mp(NetContext *, s32);
/* Sends RPC command 15 with the code RSLV and no socket (probably aborts a pending name lookup).
   Returns 0 or -1. */
s32 func_L00_00568428(s32 arg) {
    NetContext *context = net_context_get_mp(0);
    if (context == 0) return -1;
    net_unlock_mp();
    net_rpc_command_fifteen(context->f14, context->f54, 0, 0x52534C56);
    if (func_L00_00566950() < 0) {
        return net_return_mp(context, -1);
    }
    return net_return_mp(context, 0);
}
