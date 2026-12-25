/* cflags: -mcheck-zero-division */
#include "common.h"
#include "names/core.h"

typedef struct MpegArena MpegArena;
struct MpegArena {
    s32 f0;
    s32 f4;
    s32 f8;
};

s32 mpeg_error(s32, void *);
extern s32 D_00195688_[];
#define D_00195688 (D_00195688_[0])

/* Allocates `size` bytes aligned to `alignment` from an arena. Returns 0 and reports an error when it
   does not fit. */
s32 mpeg_alloc_aligned(s32 decoder, MpegArena *arena, s32 size, u32 alignment) {
    s32 start;
    u32 end;

    start = ((u32) ((arena->f8 + alignment) - 1) / alignment) * alignment;
    end = start + size;
    if ((u32) (arena->f0 + arena->f4) < end) {
        mpeg_error(decoder, &D_00195688);
        return 0;
    }
    arena->f8 = end;
    return start;
}
