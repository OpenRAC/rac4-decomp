/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xBC];
    s16 class_id;
    u8 padBE[0x42];
} Moby;

extern Moby *moby_array;
extern Moby *moby_array_end;
extern void mission_board_post_offers(Moby *, void *);

/* Visits entries whose type is 0x26CA. */
void mission_boards_post_offers_all(void *arg)
{
    Moby *p;
    for (p = moby_array; p < moby_array_end; p++) {
        if (p->class_id == 0x26CA)
            mission_board_post_offers(p, arg);
    }
}
