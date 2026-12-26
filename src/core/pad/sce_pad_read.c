/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} PadDmaData;
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadPortState;
extern PadPortState pad_port_states[2][4];
extern void libc_memcpy(void *, void *, s32);
extern void pad_get_dma_data(s32, s32, void *);

/* from rac3-decomp's func_0012F3F8 */
s32 sce_pad_read(s32 port, s32 slot, void *dst) {
    PadDmaData out;
    if (pad_port_states[port][slot].open == 0) {
        return 0;
    }
    pad_get_dma_data(port, slot, &out);
    libc_memcpy(dst, &out, ((s32 *)&out)[0x18]);
    return ((s32 *)&out)[0x18];
}
