/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* Ported from rac3-decomp's func_L39_006E0B18 (src/levels/39_multiplayer_menu/L39_006E0B18.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 net_socket_connect_mp();

/* Passes the call on to one other function. The arguments stay in their registers. Levels share
   the code of this wrapper and call other functions with it. */
s32 func_L00_005663B0(void) {
    return net_socket_connect_mp();
}
