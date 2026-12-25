#include "common.h"

s32 D_00222080 = 0;
s32 D_00222078 = 0;

/* Returns the counter class's table for interface 19 (12 bytes) or 20 (8 bytes) and stores the
   size; NULL otherwise. From rac3-decomp's func_L04_00313D88. */
s32 *func_L01_004CA948(s32 a0, s32 interface_id, s32 *size) {
    switch (interface_id) {
    case 19:
        *size = 12;
        return &D_00222080;
    case 20:
        *size = 8;
        return &D_00222078;
    }
    return 0;
}
