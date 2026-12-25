/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 f0; s32 f4; char _p8[0xAC]; s32 fB4; } Type1;
typedef struct { s32 f0; s32 f4; } Type2;
extern s32 func_01E9F728(s32 *, s32, s32);
extern s32 D_00167F20;
extern void (*D_00167F1C)(Type1 *, Type2 *, s32);

/* Records the player in the query, lets the responder hook filter it and add data, then sends
   the reply unless the hook declined. */
s32 func_01E9F690(Type1 *query, Type2 *reply, s32 player) {
    s32 v;
    query->f0 = player;
    v = D_00167F20;
    reply->f0 = 1;
    query->fB4 = v;
    if (D_00167F1C != 0) {
        D_00167F1C(query, reply, v);
        if (reply->f0 == 0) {
            return 0;
        }
    }
    return func_01E9F728(&reply->f4, query->f4, player);
}
