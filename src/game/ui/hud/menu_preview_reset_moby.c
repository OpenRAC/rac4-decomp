#include "common.h"
#include "names/game.h"

extern void moby_init(void *, s32, s32);
extern void fill_words(void *, s32, s32);
extern void moby_update_bounds(void *);
/* Preserve and clear object storage, then refresh an enabled object. */
void menu_preview_reset_moby(char *p, s32 arg)
{
    void *saved = *(void **)(p + 0xac);
    moby_init(p, arg, 0);
    *(void **)(p + 0xac) = saved;
    fill_words(saved, 0, 0x80);
    if (!(*(u16 *)(p + 0x34) & 4))
        moby_update_bounds(p);
}
