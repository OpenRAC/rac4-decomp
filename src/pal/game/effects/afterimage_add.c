#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Type1 {
    char _p0[0x23];
    u8 f23;
    char _p24[0x30 - 0x24];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 f34;
    char _p36[0x38 - 0x36];
    u64 f38;
    char _p40[0x60 - 0x40];
    s32 f60;
    char _p64[0x70 - 0x64];
    f32 f70;
    u16 f74;
    char _p76[0x98 - 0x76];
    s32 f98;
    char _p9C[0xBC - 0x9C];
    s16 fBC;
} Type1;

typedef struct {
    char _p0[0x100];
    s32 f100[4];
    s32 f110[4];
    Type1 *f120[4];
    f32 f130[4];
    s32 f140;
    Type1 *f144;
    s32 f148;
} Type2;

typedef struct {
    char _p0[0x2EF0];
    Type1 *f2EF0;
} Type3;

extern s32 is_online_game;
extern s32 D_0021EE58;
extern Type3 *hero_list[];
extern Type1 *moby_spawn_pal(s32, s32);
extern void moby_set_streamed_class(Type1 *);

/* Adds a copy of the source moby to the owner's list of up to four: it spawns the same class,
   copies its look and sets its alpha, then stores the two extra values. Does nothing when full
   or when the third argument is 9 or more. */
void afterimage_add(Type2 *self, s32 kind, s32 id, f32 value)
{
    Type1 *obj;
    s32 flag;

    if (self->f148 == 4 || id >= 9) {
        return;
    }
    flag = 0;
    if (is_online_game == 0 && D_0021EE58 == 1 && self->f144->fBC == 0x23F7) {
        if (hero_list[1]->f2EF0 == self->f144) {
            flag = 1;
        }
    }
    obj = moby_spawn_pal(self->f144->fBC, 0x80);
    if (obj == 0) {
        return;
    }
    obj->f74 = self->f144->f74;
    obj->f32 = self->f144->f32;
    obj->f38 = self->f144->f38;
    obj->f70 = self->f144->f70;
    obj->f60 = self->f144->f60;
    obj->f31 = 1;
    obj->fBC = 3;
    obj->f30 = 0;
    obj->f34 = 0x80A;
    obj->f34 |= self->f144->f34 & 0x8000;
    obj->f98 = 0;
    if (flag) {
        moby_set_streamed_class(obj);
    }
    obj->f23 = kind;
    self->f110[self->f148] = id;
    self->f100[self->f148] = kind;
    self->f130[self->f148] = value;
    self->f120[self->f148] = obj;
    self->f148++;
}
