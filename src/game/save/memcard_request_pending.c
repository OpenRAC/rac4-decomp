#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern u32 memcard_request_flags;

/* Returns nonzero when a memory card request of `kind` is pending (the matching bit of the
   request flags). */
u32 memcard_request_pending(s32 kind)
{
    u32 pending = 0;
    switch (kind) {
    case 1:
        pending = memcard_request_flags & 0x2;
        break;
    case 3:
        pending = memcard_request_flags & 0x4;
        break;
    case 4:
        pending = memcard_request_flags & 0x10;
        break;
    case 6:
        pending = memcard_request_flags & 0x800;
        break;
    case 5:
        pending = memcard_request_flags & 0x8;
        break;
    case 7:
        pending = memcard_request_flags & 0x200;
        break;
    }
    return pending;
}
