#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Pvar {
    s32 x0;
    u8 pad4[0x38];
    u8 slot;
    u8 pad3D;
    u8 x3E;
    u8 pad3F[0x9];
    u8 *x48;
    s32 x4C;
    u8 pad50[0x18];
    s32 x68;
    s32 x6C;
} Pvar;

extern s32 control_layout[];
extern s32 camera_invert_yaw[][10];
extern s32 camera_invert_pitch[][10];
typedef struct Stats {
    u8 pad0[0x18];
    s32 a[3][4];
    s32 b[3][4];
} Stats;
extern Stats game_settings;
extern void pad_reset_input(s32);
extern void fill_words(void *, s32, s32);

/* Gives the lesson's player its own pad data, control layout and camera invert options back,
   clears the pad's input state, and zeroes the 16 bytes at +0x120 and the byte at +0x2ED3 of the
   player. */
void lesson_restore_player_controls(u8 *moby) {
    Pvar *pv;

    pv = *(Pvar **)(moby + 0xAC);
    *(s32 *)(pv->x48 + 0x2F00) = pv->x4C;
    control_layout[*(s32 *)(pv->x48 + 0x2F10)] = pv->x3E;
    camera_invert_yaw[control_layout[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x68 >> 31;
    game_settings.b[control_layout[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x68 >> 31;
    camera_invert_pitch[control_layout[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x6C >> 31;
    game_settings.a[control_layout[*(s32 *)(pv->x48 + 0x2F10)]][pv->slot] = (u32)pv->x6C >> 31;
    pad_reset_input(*(s32 *)(pv->x48 + 0x2F00));
    fill_words((void *)(*(s32 *)(pv->x48 + 0x2F00) + 0x354), 0, 0x1C);
    fill_words((void *)(*(s32 *)(pv->x48 + 0x2F00) + 0x1E0), 0, 0x78);
    *(u128 *)(pv->x48 + 0x120) = 0;
    pv->x48[0x2ED3] = 0;
}
