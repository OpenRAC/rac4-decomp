/* cflags: @divpad */
#include "common.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} TacticalQuery;

typedef void (*Type1Callback)(s32, s32, u16 *, s32);

extern u16 tactical_query_cells[];

/* Hands one slice of a query's cell buffer to the callback, spreading the work over `steps`
   calls. Returns 1 when the last slice has been handled. */
s32 func_L01_005750C0(TacticalQuery *query, Type1Callback callback, s32 arg2, s32 arg3)
{
    s32 start;
    s32 end;

    if (query == NULL || callback == NULL || arg2 == 0) {
        return 1;
    }
    if (query->f4 == query->f6) {
        return 1;
    }

    start = (f32)query->fA * (f32)query->f4 / (f32)query->f6;
    end = (f32)query->fA * (f32)(query->f4 + 1) / (f32)query->f6;
    callback(arg2, arg3, &tactical_query_cells[(query->f8 << 10) + start], end - start);
    query->f4++;
    return query->f4 == query->f6;
}
