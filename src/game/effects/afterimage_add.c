#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x100];
    s32 alphas[4];
    s32 f110[4];
    u8 *copies[4];
    f32 f130[4];
    u8 pad140[4];
    u8 *source;
    s32 count;
} Afterimages;

extern void moby_set_streamed_class(void *arg0);
extern u8 *moby_spawn(s32 classId, s32 flags);

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern u8 *D_3367BC[];

/* Adds a copy of the source moby to the owner's list of up to four: it spawns the same class,
   copies its look and sets its alpha, then stores the two extra values. Does nothing when full
   or when the third argument is 9 or more. */
void afterimage_add(Afterimages *owner, s32 alpha, s32 arg2, f32 arg3) {
    u8 *copy;
    s32 is_hero_copy;

    if (owner->count == 4 || arg2 >= 9) {
        return;
    }
    is_hero_copy = 0;
    if (is_online_game == 0 && D_0021EDD8 == 1 && *(s16 *)(owner->source + 0xBC) == 0x23F7 && *(u8 **)(D_3367BC[0] + 0x2EF0) == owner->source) {
        is_hero_copy = 1;
    }
    copy = moby_spawn(*(s16 *)(owner->source + 0xBC), 0x80);
    if (copy == 0) {
        return;
    }
    *(u16 *)(copy + 0x74) = *(u16 *)(owner->source + 0x74);
    *(u16 *)(copy + 0x32) = *(u16 *)(owner->source + 0x32);
    *(u64 *)(copy + 0x38) = *(u64 *)(owner->source + 0x38);
    *(f32 *)(copy + 0x70) = *(f32 *)(owner->source + 0x70);
    *(u32 *)(copy + 0x60) = *(u32 *)(owner->source + 0x60);
    *(u8 *)(copy + 0x31) = 1;
    *(s16 *)(copy + 0xBC) = 3;
    *(u8 *)(copy + 0x30) = 0;
    *(u16 *)(copy + 0x34) = 0x80A;
    *(u16 *)(copy + 0x34) |= *(u16 *)(owner->source + 0x34) & 0x8000;
    *(s32 *)(copy + 0x98) = 0;
    if (is_hero_copy != 0) {
        moby_set_streamed_class(copy);
    }
    *(s8 *)(copy + 0x23) = alpha;
    owner->f110[owner->count] = arg2;
    owner->alphas[owner->count] = alpha;
    owner->f130[owner->count] = arg3;
    owner->copies[owner->count] = copy;
    owner->count++;
}
