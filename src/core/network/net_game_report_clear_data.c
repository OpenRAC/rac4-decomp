#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 libc_memset(void *, s32, s32);
extern s32 net_game_report_data_view[];
#define D_00172638 (D_00172638_[0])

/* Zeroes the 0x100 bytes at `net_game_report_data`. */
void net_game_report_clear_data(void) {
    libc_memset(&net_game_report_data, 0, 0x100);
}
