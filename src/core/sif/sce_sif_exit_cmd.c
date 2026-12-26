#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 remove_dmac_handler(s32, s32);
s32 disable_dmac_safe(s32);
extern s32 sif_cmd_initialized_view[];
extern s32 sif_cmd_dmac_handler_id_short_view[];
#define D_00164698 (D_00164698_[0])
#define D_1A6094 (D_1A6094_[0])

/* Shuts down the SIF command layer: masks its DMA interrupt, removes the handler and clears the
   initialized flag. */
void sceSifExitCmd(void) {
    disable_dmac_safe(5);
    remove_dmac_handler(5, sif_cmd_dmac_handler_id_short);
    sif_cmd_initialized = 0;
}
