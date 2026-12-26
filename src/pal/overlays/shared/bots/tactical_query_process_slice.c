/* cflags: @divpad */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[4];
    u16 slice_index;
    u16 step_count;
    u16 buffer_index;
    u16 cell_count;
} TacticalQuery;

typedef void (*Type1Callback)(s32, s32, u16 *, s32);

extern u16 tactical_query_cells[];

/* Hands one slice of a query's cell buffer to the callback, spreading the work over `steps`
   calls. Returns 1 when the last slice has been handled. */
s32 tactical_query_process_slice(TacticalQuery *query, Type1Callback callback, s32 arg2, s32 arg3)
{
    s32 start;
    s32 end;

    if (query == NULL || callback == NULL || arg2 == 0) {
        return 1;
    }
    if (query->slice_index == query->step_count) {
        return 1;
    }

    start = (f32)query->cell_count * (f32)query->slice_index / (f32)query->step_count;
    end = (f32)query->cell_count * (f32)(query->slice_index + 1) / (f32)query->step_count;
    callback(arg2, arg3, &tactical_query_cells[(query->buffer_index << 10) + start], end - start);
    query->slice_index++;
    return query->slice_index == query->step_count;
}
