#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x7F];
    u32 fA0;
    u8 padA4[8];
    s32 fAC;
    u8 padB0[0x50];
} O_0046B930;

__asm__(".extern D_22140C, 16");
__asm__(".extern D_221410, 16");
__asm__(".extern D_0021DDB8, 16");
__asm__(".extern D_2213F0, 16");
volatile u8 D_0021F1E8[1] = { 0 };
extern O_0046B930 *D_22140C;
extern O_0046B930 *D_221410;
extern u32 game_frame_count;
extern s32 D_2213F0;
extern s32 func_004700F0(s32);
extern void moby_init(O_0046B930 *, s32, s32);
extern void fill_words(s32, s32, s32);
extern void func_0046D5C0(void);
extern void func_0046D600(void);

/* Returns a free moby set up for class a with pvar_size bytes of private data, or 0 when no slot or no
   room is left. A freed slot is reused only after its timestamp has passed. */
O_0046B930 *moby_spawn(s32 class_id, s32 pvar_size) {
    O_0046B930 *p;
    s32 pvars;

    p = D_22140C;
    if (p < D_221410) do {
        if (p->f20 < 0xFE) continue;
        if (game_frame_count < p->fA0) continue;
        pvars = 0;
        if (pvar_size) pvars = func_004700F0(pvar_size);
        if (pvars == 0 && pvar_size) break;
        if (p->f20 == 0xFF) *((u8 *)p + 0x120) = p->f20;
        moby_init(p, class_id, 1);
        p->fAC = pvars;
        if (pvar_size) fill_words(pvars, 0, pvar_size);
        if (D_2213F0) D_2213F0 = D_2213F0 - 1;
        return p;
    } while (++p < D_221410);
    if (D_0021F1E8[0]) {
        func_0046D5C0();
        func_0046D600();
    }
    return 0;
}
