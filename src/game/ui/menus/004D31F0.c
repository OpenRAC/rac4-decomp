#include "common.h"
#include "names/core.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad0;
    s32 unk4;
    s32 unk8;
    s32 padC[4];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 pad2C[8];
    u8 pad4C[3];
    u8 unk4F;
    u8 unk50;
    u8 pad51[3];
    s32 unk54;
    s32 pad58[2];
    s32 unk60;
} Type004D31F0;

typedef struct {
    s32 pad0[3];
    s32 unkC;
    s32 unk10;
} Type23AB00;

extern s32 sce_gs_sync_v(s32 arg0);
extern void func_004D31A0(void);
extern void func_004D3748(s32 arg0);
extern void func_004E7638(void);
extern void func_004E7830(s32 mask);
extern void func_004E7D90(s32 arg0, s32 arg1, s32 arg2);

extern Type004D31F0 pause_menu;
extern Type23AB00 D_0023AB00[];
extern s32 D_0021EDE8;
extern s32 D_0021EDEC;
extern s32 D_00221E28;
extern s32 D_001D3F44[];
extern s32 D_001DFCF4[];
extern s32 vram_alloc_base;
extern s32 frame_counter;

/* Unless the reload flag says the memory is already set up, carves the pause menu's buffers out
   of the level memory and restarts its allocators; then clears the three status bytes. */
void func_004D31F0(void) {
    if (pause_menu.unk4F == 0 || pause_menu.unk50 != 0) {
        s32 k = 0x30000;
        func_004E7830(1);
        sce_gs_sync_v(0);
        frame_counter++;
        pause_menu.unk60 = vram_alloc_base;
        pause_menu.unk4 = D_0023AB00[0].unkC + k;
        pause_menu.unk8 = D_0023AB00[0].unk10 + k;
        D_00221E28 = k;
        func_004D31A0();
        pause_menu.unk1C = pause_menu.unk4 + 0xC000;
        pause_menu.unk20 = pause_menu.unk8 + 0xC000;
        pause_menu.unk24 = pause_menu.unk1C + k;
        pause_menu.unk28 = pause_menu.unk20 + 0xE0000;
        pause_menu.unk4 = pause_menu.unk24 + 0xD6400;
        pause_menu.unk8 = pause_menu.unk28 + 0x61C00;
        func_004D3748(1);
        D_0021EDE8 = 0x2000;
        D_0021EDEC = 0x1000;
        func_004E7638();
        func_004E7D90(pause_menu.unk20, D_001DFCF4[0], D_001D3F44[0] << 11);
    }
    pause_menu.unk4F = 0;
    pause_menu.unk50 = 0;
    pause_menu.unk54 = 0;
}
