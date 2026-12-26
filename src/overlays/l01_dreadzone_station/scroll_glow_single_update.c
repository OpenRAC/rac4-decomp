#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    f32 *f4;
    f32 *f8;
    s32 fC;
    f32 *f10;
    f32 *f14;
    s32 f18;
    s32 f1C;
    s32 f20;
} Info;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Info *fAC;
} Obj;

typedef struct { f32 *v; } PtrWord;
typedef struct { u32 v; } Word;
extern f32 D_00221A40[];
PtrWord scroll_glow_single_glow_points = {D_00221A40};
Word scroll_glow_single_near_color = {0x7F804020};
Word scroll_glow_single_far_color = {0x00804020};
f32 scroll_glow_single_strip_widths[2] = {1.0f, 0.0f};
f32 scroll_glow_single_strip_heights[2] = {6.0f, 0.0f};
f32 scroll_glow_single_particle_sizes[2] = {4.0f, 0.0f};
extern s32 moby_scroll_glow_queue();
extern s32 moby_pool_release(void *object);

/* Initialize the object's parameters on its first update. */
void scroll_glow_single_update(Obj *self) {
    Info *p = self->fAC;
    if (self->f20 == 0) {
        self->f20 = 1;
        p->f14 = scroll_glow_single_strip_widths;
        p->f10 = scroll_glow_single_strip_heights;
        p->fC = 1;
        p->f4 = scroll_glow_single_glow_points.v;
        p->f18 = scroll_glow_single_near_color.v;
        p->f1C = scroll_glow_single_far_color.v;
        p->f8 = scroll_glow_single_particle_sizes;
        p->f0 = 0;
        p->f20 = scroll_glow_single_near_color.v;
        moby_pool_release(self);
    }
    moby_scroll_glow_queue(self);
}
