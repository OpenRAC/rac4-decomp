#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 program_end;
    s32 packet_buffer_a;
    s32 packet_buffer_b;
    s32 f14;
    s32 joint_pool;
    s32 joint_pool_table;
    s32 f20;
    char _p24[0x84];
    s32 heap_ptr;
    s32 top_ptr;
    s32 streamed_bank0_buffer;
    s32 streamed_bank1_buffer;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 memory_end;
    s32 patch_address;
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    s32 fE0;
} MemoryLayout;

extern MemoryLayout memory_layout;
extern s32 D_001723B8[];
extern u8 D_00555700[];
extern u8 D_0054D6D8[];
extern u8 D_01FFC000[];
extern u8 level_patch_load_address[];
extern u8 D_01E9A000[];
extern s32 packet_buffer_size;
extern s32 level_extra_buffer;
extern s32 current_level;
extern s32 level_patch_table;
extern s32 level_patch_download_data;
extern void *libc_memset(void *, s32, u32);

/* Whether a level number is the menu's or one of the two multiplayer ranges. */
static inline s32 is_online(s32 level) {
    return (level >= 0x29 && level < 0x38) || (level >= 0x3D && level < 0x4C) || level == 0;
}

/* Whether a level number belongs to the single-player game. */
static inline s32 is_offline(s32 level) {
    s32 offline = 1;

    if ((level >= 0x29 && level < 0x38) || (level >= 0x3D && level < 0x4C) || level == 0) {
        offline = 0;
    }
    return offline;
}

/* Lays out the main memory for a level: the buffers that grow up from the end of the program and those that grow down from the top. */
void memory_layout_init_level(void) {
    libc_memset(&memory_layout, 0, sizeof(memory_layout));
    memory_layout.f0 = 0;
    memory_layout.f4 = 0x100000;
    if (D_001723B8[0] == 0) {
        memory_layout.program_end = ((u32)D_00555700 + 0xFFF) & 0xFFFFF000;
    } else {
        memory_layout.program_end = ((u32)D_0054D6D8 + 0xFFF) & 0xFFFFF000;
    }
    memory_layout.packet_buffer_a = memory_layout.program_end;
    memory_layout.packet_buffer_b = memory_layout.packet_buffer_a + packet_buffer_size;
    memory_layout.f14 = memory_layout.packet_buffer_b + packet_buffer_size;
    if (level_extra_buffer != 0) {
        memory_layout.joint_pool = level_extra_buffer;
        memory_layout.joint_pool_table = memory_layout.f14 + 0x100000;
    } else {
        memory_layout.joint_pool = memory_layout.f14 + 0x100000;
        memory_layout.joint_pool_table = memory_layout.joint_pool + 0xC2500;
    }
    memory_layout.heap_ptr = memory_layout.f20 = memory_layout.joint_pool_table + 0x2000;
    memory_layout.fD0 = (s32)D_01FFC000;
    memory_layout.patch_address = (s32)level_patch_load_address;
    if (current_level > 0 && !(current_level >= 0x29 && current_level < 0x51) && current_level != 0x1A0A && current_level != 0x25EC) {
        memory_layout.memory_end = memory_layout.patch_address;
    } else {
        memory_layout.memory_end = (s32)D_01E9A000;
    }
    memory_layout.fC4 = memory_layout.memory_end - 0x40000;
    memory_layout.top_ptr = memory_layout.fC0 = memory_layout.fC4 - 0x4B000;
    if ((current_level >= 0x29 && current_level < 0x38) || (current_level >= 0x3D && current_level < 0x4C) || current_level == 0 || current_level < 0) {
        memory_layout.top_ptr = memory_layout.fBC = (memory_layout.top_ptr - 0x10000) & ~0x3F;
        if (current_level < 0) {
            *(s32 *)memory_layout.fBC = 0;
        }
    } else {
        memory_layout.fBC = 0;
    }
    level_patch_table = memory_layout.fBC;
    level_patch_download_data = memory_layout.fBC + 8;
    if (is_online(current_level)) {
        memory_layout.top_ptr = memory_layout.fB8 = (memory_layout.top_ptr - 0x200000) & ~0x3F;
    } else {
        memory_layout.fB8 = 0;
    }
    if (is_offline(current_level)) {
        memory_layout.streamed_bank0_buffer = (memory_layout.top_ptr - 0x32000) & ~0x3F;
        memory_layout.top_ptr = memory_layout.streamed_bank1_buffer = (memory_layout.streamed_bank0_buffer - 0x32000) & ~0x3F;
    } else {
        memory_layout.streamed_bank0_buffer = 0;
        memory_layout.streamed_bank1_buffer = 0;
    }
    memory_layout.fD4 = 0x7000000;
    memory_layout.fD8 = 0x7100000;
    memory_layout.fDC = 0x7180000;
    memory_layout.fE0 = 0x7200000;
}
