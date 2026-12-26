/* cflags: -Os -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 func_00535988(s32);
void *func_006658C0(s32);
void camera_block_look(s32);
s32 func_L00_005A00F8(void);
s32 camera_scripted_move(void *);
s32 camera_move_with_collision(s32, void *, f32);
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;

/* Updates the scripted camera: hands it off or blocks looking as the game mode asks, moves it,
   and when its warp state is set clears byte 0x89 and calls `camera_move_with_collision`. */
void camera_scripted_update(void *camera) {
    void *vars;

    vars = *(u8 **)((u8 *)camera + 0x70) + 0xE0;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 1 && func_L00_005A00F8() != 0) {
        func_00535988(*(s32 *)((u8 *)camera + 0x94));
        return;
    }
    if (multiplayer_match_mode != 1) {
        camera_block_look(*(s32 *)((u8 *)camera + 0x94));
        *(s32 *)((u8 *)func_006658C0(*(s32 *)((u8 *)camera + 0x94)) + 0x3F4) = 2;
    }
    camera_scripted_move(camera);
    if (*(s32 *)((u8 *)vars + 0x40) != 0) {
        *(s8 *)((u8 *)camera + 0x89) = 0;
        camera_move_with_collision(*(s32 *)((u8 *)camera + 0x94), (u8 *)camera + 0x30, 0.5f);
    }
}
