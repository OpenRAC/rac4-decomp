#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 local_client_index[];
extern u8 *guber_event_alloc(void);
extern void copy_aligned(void *, const void *, u32);

s32 net_receive_guber_event(s32 arg0, s32 arg1, s32 arg2, u32 *arg3)
{
    s32 n = ((*arg3 >> 4) & 0x3F) + 12;

    if (local_client_index[0] != arg2) {
        u8 *p = guber_event_alloc();
        copy_aligned(p, arg3, n);
        *(s32 *)(p + 0x50) = -1;
    }
    return n;
}
