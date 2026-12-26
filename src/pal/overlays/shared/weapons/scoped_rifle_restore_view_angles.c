/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct ScopeHero ScopeHero;

typedef struct HeroVtable {
    u8 pad0[0x4C];
    s32 (*get_view_index)(ScopeHero *);
} HeroVtable;

struct ScopeHero {
    u8 pad0[0x14];
    HeroVtable *vtable;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
};

f32 D_L01_00221070[4] = {0.03f, 0.03f, 0.03f, 0.03f};
f32 D_L01_00221080[4] = {0.4f, 0.4f, 0.4f, 0.4f};
f32 D_L01_00221090[4] = {0.0f, 0.0f, 0.0f, 0.0f};
f32 D_L01_002210A0[4] = {0.0261799395f, 0.0261799395f, 0.0261799395f, 0.0261799395f};
extern f32 D_L01_00222930[4];
extern f32 D_L01_00222940[4];
extern f32 D_L01_00222950[4];
extern f32 D_L01_00222960[4];
extern s32 D_L01_0021EC94;
extern void camera_set_fov(s32, s32, s32, f32, f32, f32, f32);
extern void lod_set_distances_for_zoom(s32);

// If obj is set and its byte 0x266D is nonzero, gets idx from method 0x4C of obj->f14 and copies entry idx of D_L01_00221070/80/90/A0 into D_L01_00222940/50/60/30; if arg1 is set, also calls `camera_set_fov`(idx, 0, 3, ...), sets D_L01_0021EC94 to 0xE0 and calls `lod_set_distances_for_zoom`(1).
void scoped_rifle_restore_view_angles(ScopeHero *obj, s32 arg1)
{
    s32 idx;

    if (obj == 0 || obj->is_local == 0) {
        return;
    }
    idx = obj->vtable->get_view_index(obj);
    D_L01_00222940[idx] = D_L01_00221070[idx];
    D_L01_00222950[idx] = D_L01_00221080[idx];
    D_L01_00222960[idx] = D_L01_00221090[idx];
    D_L01_00222930[idx] = D_L01_002210A0[idx];
    if (arg1 != 0) {
        camera_set_fov(idx, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        D_L01_0021EC94 = 0xE0;
        lod_set_distances_for_zoom(1);
    }
}
