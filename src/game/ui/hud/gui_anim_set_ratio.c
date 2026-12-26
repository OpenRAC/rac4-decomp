/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 x, y;
} Point;

/* One key frame's value: a pair of numbers or a colour, in a quadword of its own. */
typedef union {
    Point point;
    s32 color;
} __attribute__((aligned(16))) Key;

typedef struct {
    u8 pad00[0xC];
    s32 flags;
    u8 pad10[4];
    Point position;
    Point size;
    u8 pad24[0xC];
    s32 color;
} Widget;

typedef struct {
    u8 pad00[0x44];
    f32 scale;
} GuiAnimWidget;

typedef struct {
    s32 active;
    u8 pad04[0x10];
    Widget *target;
    f32 *times[6];
    f32 *values[6];
    s32 counts[6];
    u8 pad60[4];
    f32 time;
} Animation;

u8 gui_anim_value_sizes[6] = { 2, 3, 2, 1, 1, 1 };

/* Fills a key frame's pair of values. */
static __inline__ void set_point(Key *key, f32 x, f32 y) {
    key->point.x = x;
    key->point.y = y;
}

extern GuiAnimWidget *gui_sprite_cast(Widget *);
extern void point_lerp(Point *, Point *, Point *, f32);
extern void float_lerp(f32 *, f32 *, f32 *, f32);
extern void color_lerp(s32 *, s32 *, s32 *, f32);
extern s32 func_00502410(u32 *, u32);

/* Sets the widget's position, size, visibility, colour and scale from the key frames at a point between 0 and 1. */
void gui_anim_set_ratio(Animation *anim, f32 t) {
    s32 i;

    if (anim->target != 0) {
        if (t < 0.0f || 1.0f < t) {
            return;
        }
        for (i = 0; i < 6; i++) {
            if (anim->times[i] != 0) {
                s32 prev = 0;
                s32 next;
                s32 key;
                s32 stride;
                f32 *times;
                f32 *values;
                f32 frac;
                Key from;
                Key position;
                Key size;
                Key color;
                f32 scale;
                GuiAnimWidget *object;

                anim->time = t;
                next = 0;
                for (key = 0; anim->times[i][key] >= 0.0f; key++) {
                    if (next < anim->counts[i] && anim->times[i][key] <= anim->time) {
                        prev = next;
                        next = prev + 1;
                    } else {
                        break;
                    }
                }
                stride = gui_anim_value_sizes[i];
                times = anim->times[i];
                values = anim->values[i];
                frac = (anim->time - times[prev]) / (times[next] - times[prev]);
                scale = 0.0f;
                object = gui_sprite_cast(anim->target);
                switch (i) {
                case 0:
                    set_point(&from, values[prev * stride], values[prev * stride + 1]);
                    set_point(&position, values[next * stride], values[next * stride + 1]);
                    point_lerp(&anim->target->position, &from.point, &position.point, frac);
                    break;
                case 2:
                    set_point(&from, values[prev * stride], values[prev * stride + 1]);
                    set_point(&size, values[next * stride], values[next * stride + 1]);
                    point_lerp(&anim->target->size, &from.point, &size.point, frac);
                    break;
                case 5:
                    from.color = ((s32 *)values)[prev * stride];
                    color.color = ((s32 *)values)[next * stride];
                    color_lerp(&anim->target->color, &from.color, &color.color, frac);
                    break;
                case 3: {
                    s32 visible = func_00502410((u32 *)values, prev);
                    Widget *target = anim->target;

                    if (visible) {
                        target->flags |= 1;
                    } else {
                        target->flags &= ~1;
                    }
                    break;
                }
                case 4:
                    if (object != 0) {
                        f32 low, high;
                        low = times[prev * stride];
                        high = times[prev * stride + 1];
                        float_lerp(&scale, &low, &high, frac);
                        object->scale = scale;
                    }
                    break;
                }
            }
        }
    } else {
        anim->active = 0;
    }
}
