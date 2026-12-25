#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Answer of the IOP's sound driver to a read of the disc; the IOP writes it by DMA. */
typedef struct {
    volatile u32 count; /* volatile: the IOP's sound driver */
    s32 pad04[3];
    volatile s32 error; /* volatile: the IOP's sound driver */
} CdState;

extern CdState D_001C1F80;
extern s32 sce_cd_get_error(void);

s32 snd_streaming_ready = 0;

/* The error of the last read of the disc: the one the sound driver left when it owns the drive, else the drive's own. */
s32 func_00159570(void) {
    if (snd_streaming_ready == 0) {
        return sce_cd_get_error();
    }
    return D_001C1F80.error;
}
