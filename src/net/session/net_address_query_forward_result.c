/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 a, b; } P8;
typedef struct Obj Obj;
struct Obj { char _p0[0x44]; void (*callback)(Obj *, s32, s32, P8, s32, s32); s32 callback_context; };
/* Forwards a finished query to the stored callback, with a zero third argument and the stored
   context. */
void net_address_query_forward_result(Obj *query, s32 a1, P8 p, s32 a3) {
    query->callback(query, a1, 0, p, a3, query->callback_context);
}
