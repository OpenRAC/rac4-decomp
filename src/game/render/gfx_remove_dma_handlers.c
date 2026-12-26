#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gfx_vif1_dma_handler_id;
extern s32 D_00221E4C;
extern void remove_dmac_handler(s32, s32);
extern void disable_dmac_safe(s32);

/* Clears a pending vertical blank status and turns the two interrupt handlers off. */
void gfx_remove_dma_handlers(void) {
    if (*(volatile u32 *)0x1000E010 & 0x20000) {
        *(volatile u32 *)0x1000E010 = 0x20000;
    }
    remove_dmac_handler(1, gfx_vif1_dma_handler_id);
    remove_dmac_handler(15, D_00221E4C);
    disable_dmac_safe(1);
    gfx_vif1_dma_handler_id = 0;
    D_00221E4C = 0;
}
