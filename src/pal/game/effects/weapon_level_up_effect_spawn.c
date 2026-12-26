#include "common.h"
#include "names/pal/game.h"

typedef struct Row48 {
    u8 unknown0[0x1C];
    s32 active;
    u8 unknown20[0x10];
} Row48;

typedef struct Row80 {
    u8 unknown0[0x44];
    s32 active;
    u8 unknown48[8];
} Row80;

extern Row48 D_00224FD0[];
extern Row80 D_00225210[];
extern u8 *moby_spawn_pal(s32 classId, s32 flags);
extern void func_00474368(void *object, s32 state, s32 animation);
extern s32 point_light_add(const void *position, f32 x, f32 y, f32 z, f32 w, f32 size);

/* Spawns a moby of class 0x24EE tied to the given entity, clears its two effect tables and
   allocates its light. */
void weapon_level_up_effect_spawn(u8 *entity, void *user_data)
{
    u8 *moby = moby_spawn_pal(0x24EE, 0x80);
    if (moby && entity && user_data) {
        u8 *vars;
        s32 i;
        moby[0x30] = 0xFF;
        *(u16 *)(moby + 0x32) = 0xFF;
        vars = *(u8 **)(moby + 0xAC);
        func_00474368(moby, 0, -1);
        for (i = 11; i >= 0; i--)
            D_00224FD0[i].active = 0;
        for (i = 127; i >= 0; i--)
            D_00225210[i].active = 0;
        *(s32 *)(vars + 0x10) = point_light_add(moby + 0x10, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        *(u8 **)(vars + 0x18) = entity;
        *(s32 *)(vars + 0x14) = *(s16 *)(entity + 0xBC);
        *(void **)(vars + 0x1C) = user_data;
    }
}
