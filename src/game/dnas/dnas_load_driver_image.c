/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CFA00 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/core.h"
#include "names/game.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_chain_b(s32, s32, s32, u32);

extern s32 dnas_validate_driver_elf(u8 *);
extern void sif_rpc_init(s32);
extern s32 sce_sif_init_iop_heap(void);
extern s32 sce_sif_alloc_iop_heap(s32);
extern void flush_cache(s32);
extern s32 sif_set_dma(s32 *, s32);
extern s32 sif_dma_status(s32);
extern s32 sif_load_iop_module_buffer(s32, s32, s32);
extern s32 sif_free_iop_heap(s32);

/* Transfer size bytes of the validated image to IOP memory. Return the module
 * load result or -1. */
s32 dnas_load_driver_image(u8 *image, s32 size) {
    s32 transfer[4];
    s32 address = 0;
    s32 ret = -1;
    s32 dma_id;

    DNAS_BEGIN(func_003F4F10, 0, func_00404B10);
    sif_rpc_init(0);
    if (sce_sif_init_iop_heap() >= 0 && dnas_validate_driver_elf(image) >= 0) {
        address = sce_sif_alloc_iop_heap(size);
        if (address != 0) {
            transfer[0] = (s32)image;
            transfer[2] = size;
            transfer[1] = address;
            transfer[3] = 0;
            flush_cache(0);
            dma_id = sif_set_dma(transfer, 1);
            if (dma_id != 0) {
                while ((dma_id = sif_dma_status(dma_id)) >= 0) {
                }
                ret = -1;
                if (sif_load_iop_module_buffer(address, 0, 0) >= 0) {
                    ret = sif_free_iop_heap(address) < 0 ? -1 : 0;
                }
            }
        }
    }
    if (address != 0) {
        sif_free_iop_heap(address);
    }
    DNAS_END(func_003F4F10, 0, func_00404B10);
    return ret;
}
