#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[512];
    u8 b200[48];
    u128_t v230;
    u8 pad240[675 - 576];
    u8 b2A3;
    u8 pad2A4[696 - 676];
    f32 f2B8;
    u8 pad2BC[712 - 700];
    f32 f2C8;
    u8 pad2CC[1120 - 716];
} Ent003EC730;
typedef struct {
    u8 pad0[0x7D];
    u8 takeover_mode;
    s16 exit_transition;
    u8 pad80[0x86 - 0x80];
    s16 kind;
    u8 pad88[0x94 - 0x88];
    s32 player_index;
} Camera;
typedef struct {
    u8 pad0[0xFC];
    s32 camera_state;
    s32 x100;
} Hero;
extern Ent003EC730 cameras[];

/* from rac3-decomp's func_L01_003EC990, constants adapted */
void camera_swing_check(Camera *obj) {
    u8 *e = (u8 *)cameras + obj->player_index * 0x470;
    Hero *s = (Hero *)(e + 0x150);
    if (s->camera_state != obj->kind && s->x100 != 6) {
        obj->takeover_mode = 0;
        obj->exit_transition = 3;
    }
}
