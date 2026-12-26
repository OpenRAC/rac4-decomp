#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L00_00599928(s32, s32);
extern u8 view_cameras_short[];

/* When the hoverbike's rider is a player with +0x266D set, calls func_L00_00599928 and writes a
   fixed set of values to the record of `view_cameras_short` for that player, probably camera settings. */
void hoverbike_set_rider_view(u8 *moby) {
    u8 *vehicle = *(u8 **)(*(u8 **)(moby + 0xAC) + 0x170);
    u8 *hero = *(u8 **)(vehicle + 0x2B8);

    func_L00_0066D220(9, 0, moby);
    if (hero != 0 && *(u8 *)(hero + 0x266D) != 0) {
        func_L00_00599928(0x12, *(s32 *)(hero + 0x2F00));
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(f32 *)(view + 0x20) = 0.3f;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(s32 *)(view + 0x28) = 0x18;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(s32 *)(view + 0x2C) = 0;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(f32 *)(view + 0x30) = 0.1f;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(s32 *)(view + 0x38) = 0x18;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(s32 *)(view + 0x2C) = 0;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(f32 *)(view + 0x40) = 0.01f;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(s32 *)(view + 0x48) = 0x18;
        }
        {
            s32 (*get_player_index)(void *) = *(s32 (**)(void *))(*(u8 **)(hero + 0x14) + 0x4C);
            u8 *view = view_cameras_short + get_player_index(hero) * 0x470;
            *(s32 *)(view + 0x2C) = 0;
        }
    }
}
