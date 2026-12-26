#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x7F];
    u32 reuse_frame;
    u8 padA4[8];
    s32 pvars;
    u8 padB0[0x50];
} Moby;

__asm__(".extern D_22140C, 16");
__asm__(".extern D_221410, 16");
__asm__(".extern D_0021DDB8, 16");
__asm__(".extern D_2213F0, 16");
volatile u8 D_0021F1E8[1] = { 0 };
extern Moby *moby_list_start_short;
extern Moby *moby_list_end_short;
extern u32 game_frame_count;
extern s32 D_2213F0;
extern s32 moby_vars_alloc(s32);
extern void moby_init(Moby *, s32, s32);
extern void fill_words(s32, s32, s32);
extern void func_0046D5C0(void);
extern void func_0046D600(void);

/* Returns a free moby set up for class a with pvar_size bytes of private data, or 0 when no slot or no
   room is left. A freed slot is reused only after its timestamp has passed. */
Moby *moby_spawn(s32 class_id, s32 pvar_size) {
    Moby *p;
    s32 pvars;

    p = moby_list_start_short;
    if (p < moby_list_end_short) do {
        if (p->state < 0xFE) continue;
        if (game_frame_count < p->reuse_frame) continue;
        pvars = 0;
        if (pvar_size) pvars = moby_vars_alloc(pvar_size);
        if (pvars == 0 && pvar_size) break;
        if (p->state == 0xFF) *((u8 *)p + 0x120) = p->state;
        moby_init(p, class_id, 1);
        p->pvars = pvars;
        if (pvar_size) fill_words(pvars, 0, pvar_size);
        if (D_2213F0) D_2213F0 = D_2213F0 - 1;
        return p;
    } while (++p < moby_list_end_short);
    if (D_0021F1E8[0]) {
        func_0046D5C0();
        func_0046D600();
    }
    return 0;
}
