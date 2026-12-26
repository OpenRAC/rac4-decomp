#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 hit_counter_activation_interface __attribute__((section(".sdata"))) = 0;
s32 hit_counter_progress_interface __attribute__((section(".sdata"))) = 0;

/* Returns the counter class's table for interface 19 (12 bytes) or 20 (8 bytes) and stores the
   size; NULL otherwise. From rac3-decomp's func_L04_00313D88. */
s32 *hit_counter_get_interface(s32 a0, s32 interface_id, s32 *size) {
    switch (interface_id) {
    case 19:
        *size = 12;
        return &hit_counter_activation_interface;
    case 20:
        *size = 8;
        return &hit_counter_progress_interface;
    }
    return 0;
}
