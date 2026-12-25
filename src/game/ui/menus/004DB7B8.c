#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct Model {
    u8 pad[0x10];
    u8 count;
} Model;
typedef struct Res {
    u8 pad[0x48];
    Model *models[1];
} Res;
typedef struct Obj {
    u8 pad[0x24];
    Res *res;
    u8 pad28[0x1C];
    f32 frame;
    u8 pad48[0x18];
    s32 color;
    u8 pad64[0x94];
    f32 scale;
} Obj;
typedef struct Anim {
    u8 pad[0x13C0];
    s32 seq[4];
    s32 total;
    s32 cur;
    s32 n;
    s32 off;
    u8 flip;
} Anim;
extern Anim D_00321B98;
extern s32 frame_counter;
extern f32 math_sin(f32);
extern Obj *func_0046D820(s32 arg0);
extern void func_0046E728(Obj *);
extern void moby_update_pose(Obj *);
extern void moby_start_anim_blend(Obj *, Model *, s32, f32, s32);
extern void moby_update_bounds(Obj *);
extern s32 rand_below(s32 a0);

/* Pulses the color and scale of the skin screen models and picks a new random animation for both
   when the current one is about to end. */
void func_004DB7B8(void)
{
    Anim *screen = &D_00321B98;
    s32 picked_new = 0;
    Obj *moby;
    s32 i;

    moby = func_0046D820(0);
    if (moby != 0) {
        s32 brightness = math_sin((f32)((frame_counter & 0x3F) - 0x20) * 0.09817477f) * 32.0f + 96.0f;
        *(s32 *)((u8 *)moby + 0x60) = (brightness << 24) | (brightness << 16) | (brightness << 8) | 0x80;
        moby->scale = math_sin((f32)((frame_counter & 0x1FF) - 0x100) * 0.012271847f) * 0.5f;
        if ((s32)moby->frame + 1 >= screen->total - screen->off) {
            i = rand_below(screen->n);
            if (i == screen->cur) {
                if (screen->flip == 0) {
                    screen->flip = 1;
                } else {
                    do {
                        i = rand_below(screen->n);
                    } while (i == screen->cur);
                    screen->flip = 0;
                }
            }
            screen->cur = i;
            screen->total = moby->res->models[i]->count;
            moby_start_anim_blend(moby, moby->res->models[screen->seq[i]], screen->seq[i], 0.0f, screen->off);
            picked_new = 1;
        }
        func_0046E728(moby);
        moby_update_pose(moby);
        moby_update_bounds(moby);
    }
    moby = func_0046D820(1);
    if (moby != 0) {
        s32 brightness = math_sin((f32)((frame_counter & 0x3F) - 0x20) * 0.09817477f) * 32.0f + 96.0f;
        *(s32 *)((u8 *)moby + 0x60) = (brightness << 24) | (brightness << 16) | (brightness << 8) | 0x80;
        moby->scale = math_sin((f32)((frame_counter & 0x1FF) - 0x100) * 0.012271847f) * 0.5f;
        if (picked_new) {
            moby_start_anim_blend(moby, moby->res->models[screen->seq[screen->cur]], screen->seq[screen->cur], 0.0f, screen->off);
        }
        func_0046E728(moby);
        moby_update_pose(moby);
        moby_update_bounds(moby);
    }
}
