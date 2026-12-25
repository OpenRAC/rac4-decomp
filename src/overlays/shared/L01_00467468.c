#include "common.h"
extern u8 D_003A9750[];
s32 D_002218B0 = 0;
s32 D_002218B8 = 0;
/* Returns the data block for id 13, 14 or 15 and writes its size in bytes (4, 28 or 16) through
   out_size; returns 0 for any other id. */
s32 *func_L01_00467468(s32 a0, s32 id, s32 *out_size) {
    switch (id) {
    case 14:
        *out_size = 28;
        return (s32 *)D_003A9750;
    case 13:
        *out_size = 4;
        return &D_002218B0;
    case 15:
        *out_size = 16;
        return &D_002218B8;
    }
    return 0;
}
