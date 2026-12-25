#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void func_00126E20(s32);
extern void camera_build_view_matrices(void);
extern void func_004472E0(s32);
extern void func_00447BA8(void);
extern s32 func_00448A68(s32);
extern void func_00448C68(s32);
extern void func_00448D98(void);
extern void func_00449448(s32 *);
extern void gs_state_cache_begin(void *);
extern void gs_state_cache_end(void *);
extern void moby_patch_gifs(void);
extern void func_0046D3A0();
extern void func_00490C50(void);
extern void tfrag_patch_gif_tags(void);
extern void func_004E2ED0(void);
extern void func_004E4000(void *);
extern void func_004E7450(u8 *);
extern void func_004E7830(s32 mask);
extern void func_004E7990(s32 reg, u64 value, s32 retained_mode);
extern void func_004E7BE8(void);
extern void func_004E7C48(void);
extern void func_004E8298(u32 x);
extern void func_004F3B18(void);
extern void func_004F9B18(void);
extern void func_004FA8D0(void);
extern void func_004FAAA8(void);
extern void func_004FAFE8(void);
extern void func_004FB860(void);
extern void func_004FB940(void);
extern void func_004FE4A0(void);
extern void func_004FE4D8(void);

extern u8 D_00100AE0[];
u32 scene_chunk_flags = 0;
extern s32 D_002209B8;
extern s32 D_002209D8;
extern s32 D_00221210;
extern s32 D_00221218;
extern s32 D_0022121C;
extern s32 D_00221244;
extern s32 D_00221248;
extern s32 loaded_vu1_program;
extern u8 gs_state_cache[];
extern u8 D_00324480[];

/* Draws one frame of the transition scene: the parts the chunk flags enable, the queued
   callbacks, particles, objects and screen effects. */
void func_004F3898(void) {
    D_00221244 = 0;
    D_00221248 = func_00448A68(0);
    D_002209B8 = 0;
    func_00447BA8();
    camera_build_view_matrices();
    if (scene_chunk_flags & 1) {
        func_004F3B18();
    }
    if (scene_chunk_flags & 2) {
        func_004E2ED0();
        func_004E8298(0x02010000);
    }
    if (D_00221210 != 0) {
        func_004E7C48();
        func_00448C68(1);
        func_00449448(&D_00221210);
        func_00448D98();
        func_004E7BE8();
    }
    if (scene_chunk_flags & 0xC) {
        func_0046D3A0();
        func_004E8298(0x02080000);
    }
    func_00448C68(1);
    if (D_00221218 != 0) {
        func_00449448(&D_00221218);
    }
    func_004E7C48();
    func_004E7990(8, 5, 0);
    func_004E7990(0x47, 0x53001, 0);
    func_00126E20(0);
    func_00490C50();
    loaded_vu1_program = 9;
    func_004E7990(0x47, 0x5360B, 0);
    func_004E7450(D_00100AE0);
    func_00126E20(0);
    if (scene_chunk_flags & 2) {
        func_004E7830(2);
        func_004FE4A0();
        func_004E4000(D_00324480);
        func_004FE4D8();
        tfrag_patch_gif_tags();
    }
    if (scene_chunk_flags & 0xC) {
        func_004E7830(0x10);
        moby_patch_gifs();
    }
    func_00448D98();
    if (D_0022121C != 0) {
        gs_state_cache_begin(gs_state_cache);
        func_00448C68(1);
        func_00449448(&D_0022121C);
        func_00448D98();
        gs_state_cache_end(gs_state_cache);
    }
    func_004472E0(0);
    func_004F9B18();
    func_004FB860();
    if (D_002209B8 != 0) {
        func_004FA8D0();
        func_004FAAA8();
    }
    if (D_002209D8 != 0) {
        func_004FAFE8();
        D_002209D8 = 0;
    }
    func_004FB940();
}
