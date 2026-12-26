#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count;
extern u8 *moby_spawn_pal(s32, s32);
s32 volley_shot_count = 0;
s32 volley_shot_last_frame = 0;

/* Spawns a shot (class 0x1897) at the shooter's position, records velocity, speed, target and
   owner in its variables, and counts it for the volley limit. */
u8 *volley_shot_spawn(u8 *shooter, vu0_q velocity, s32 kind, f32 speed, s32 timer, s32 target, s32 owner) {
    u8 *parent;
    s32 lastTick;
    s32 tick;
    s32 resetCount;
    u8 *shot;
    u8 *model;
    f32 scale;
    f32 halfScale;
    u8 *data;
    u8 *parent1;
    u8 *parent2;
    u8 *parent3;
    u8 *parent4;
    u8 *parent5;
    u8 *parent6;
    u8 *parent7;
    u8 *parent8;
    vu0_q position;
    s32 count;
    s32 currentTick;
    s32 nextCount;

    lastTick = volley_shot_last_frame;
    tick = game_frame_count;
    resetCount = (tick < lastTick);
    if (resetCount) {
        volley_shot_count = 0;
    }
    shot = moby_spawn_pal(0x1897, 32);
    if (shot != NULL) {
        model = *(u8 **)(shot + 0x24);
        scale = *(f32 *)(model + 0x24);
        *(s32 *)(shot + 0x98) = 0;
        *(u8 *)(shot + 0x30) = *(u16 *)(shot + 0x32) = 255;
        halfScale = (scale * 0.5f);
        data = *(u8 **)(shot + 0xAC);
        *(f32 *)(shot + 0x70) = halfScale;
        parent = (parent1 = *(u8 **)(shooter + 0xB8)) == NULL      ? shooter
                 : (parent2 = *(u8 **)(parent1 + 0xB8)) == NULL ? parent1
                 : (parent3 = *(u8 **)(parent2 + 0xB8)) == NULL ? parent2
                 : (parent4 = *(u8 **)(parent3 + 0xB8)) == NULL ? parent3
                 : (parent5 = *(u8 **)(parent4 + 0xB8)) == NULL ? parent4
                 : (parent6 = *(u8 **)(parent5 + 0xB8)) == NULL ? parent5
                 : (parent7 = *(u8 **)(parent6 + 0xB8)) == NULL ? parent6
                 : (parent8 = *(u8 **)(parent7 + 0xB8)) == NULL ? parent7
                                                                : parent8;
        *(u8 **)(shot + 0xB8) = parent;
        *(u8 *)(shot + 0x20) = 0;
        position = *(vu0_q *)(shooter + 0x10);
        *(vu0_q *)(shot + 0x10) = position;
        *(s32 *)(data + 0x4) = target;
        *(vu0_q *)(data + 0x10) = velocity;
        *(f32 *)(data) = speed;
        *(u16 *)(data + 0x8) = timer;
        *(u16 *)(data + 0xA) = owner;
        *(s32 *)(data + 0xC) = 0;
        count = volley_shot_count;
        currentTick = game_frame_count;
        nextCount = (count + 1);
        volley_shot_last_frame = currentTick;
        volley_shot_count = nextCount;
    }
    return shot;
}
