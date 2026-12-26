#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

void func_00669908(void);
void func_00669A28(void);
void func_00669AA8(void);
void func_00679210(u32 a0, u64 a1, s32 a2);

extern s32 vram_depth_buffer_address[];
#define D_1DFCF8 (D_001DFCF8[0])

/* Calls three setup routines, then writes GS registers 0x47 and 0x4E (depth buffer address from
   `vram_depth_buffer_address`). */
void gs_setup_depth_state(void) {
    func_00669A28();
    func_00669908();
    func_00669AA8();
    func_00679210(0x47U, 0x5360BU, 0);
    func_00679210(0x4EU, 0x01000000 | ((s32) vram_depth_buffer_address_short >> 0xD), 0);
}
