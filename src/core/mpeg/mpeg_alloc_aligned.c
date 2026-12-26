/* cflags: -mcheck-zero-division */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct MpegArena MpegArena;
struct MpegArena {
    s32 base;
    s32 size;
    s32 next;
};

s32 mpeg_error(s32, void *);
extern s32 str_work_area_size_is_too_small_view[];
#define D_00195688 (D_00195688_[0])

/* Allocates `size` bytes aligned to `alignment` from an arena. Returns 0 and reports an error when it
   does not fit. */
s32 mpeg_alloc_aligned(s32 decoder, MpegArena *arena, s32 size, u32 alignment) {
    s32 start;
    u32 end;

    start = ((u32) ((arena->next + alignment) - 1) / alignment) * alignment;
    end = start + size;
    if ((u32) (arena->base + arena->size) < end) {
        mpeg_error(decoder, &str_work_area_size_is_too_small);
        return 0;
    }
    arena->next = end;
    return start;
}
