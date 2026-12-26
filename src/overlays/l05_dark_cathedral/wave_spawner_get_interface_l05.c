#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"

s32 wave_spawner_callbacks_l05 = 0;
s32 wave_spawner_progress_interface_l05 = 0;

/* Returns the spawner's table for a query kind and stores its size: 16 bytes for kind 11, 8
   bytes for kind 20, otherwise 0. From rac3-decomp's func_L04_00313D88. */
void *wave_spawner_get_interface_l05(s32 arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 11:
        *size = 16;
        return &wave_spawner_callbacks_l05;
    case 20:
        *size = 8;
        return &wave_spawner_progress_interface_l05;
    }
    return 0;
}
