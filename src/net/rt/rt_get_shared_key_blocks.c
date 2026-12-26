/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 b[0x40]; } Blk_40;

extern u8 *dme_key_store;

/* Copies two 0x40-byte blocks, taken from the buffer that `dme_key_store` points to, to arg0 and arg1 (unaligned). */
void rt_get_shared_key_blocks(Blk_40 *arg0, Blk_40 *arg1) {
    *arg0 = *(Blk_40 *)(dme_key_store + 0x184);
    *arg1 = *(Blk_40 *)(dme_key_store + 0x1C4);
}
