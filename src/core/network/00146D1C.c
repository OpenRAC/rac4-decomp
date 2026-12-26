/* cflags: -G0 -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 b[64];
} Blob;

extern Blob net_library_first_key_block;
extern Blob net_library_second_key_block;

/* Copies the two 64-byte blocks at `net_library_first_key_block` and `net_library_second_key_block` into a and b and returns 0. */
s32 func_00146D1C(Blob *out_first, Blob *out_second) {
    *out_first = net_library_first_key_block;
    *out_second = net_library_second_key_block;
    return 0;
}
