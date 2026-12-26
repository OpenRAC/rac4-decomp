/* cflags: @divpad -ffast-math */
#include "common.h"
#include "pal/points.h"
#include "names/game.h"

typedef struct {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    s32 f10;
    s32 f14;
} Rect;

typedef struct {
    u32 flags;
    s32 texture;
    s32 frame;
    f32 shadow_x;
    f32 shadow_y;
    u32 shadow_color;
    u32 corner_colors[4];
    f32 alpha;
} GuiSpriteParams;

typedef struct Anim Anim;
typedef struct {
    u8 pad0[8];
    void (*set)(Anim *, s32);
    u8 padC[0xC];
    s32 (*frame)(Anim *);
} AnimClass;

struct Anim {
    s32 state;
    AnimClass *type;
};

typedef struct Image Image;
typedef struct {
    u8 pad0[0x28];
    void (*place)(Image *, s32, Rect *, s32);
} ImageClass;

struct Image {
    u8 pad0[8];
    ImageClass *type;
    u32 flags;
    f32 angle;
    u8 pad14[0x10];
    f32 shadow_x;
    f32 shadow_y;
    u8 pad2C[4];
    u32 color;
    u32 shadow_color;
    u8 pad38[0xC];
    s32 color1;
    s32 color2;
    s32 color3;
    u16 texture;
    u16 bank;
    u8 duration;
    u8 timer;
    u8 state;
    u8 pad57;
    Anim *anim;
};

/* Bit n of x. */
static __inline__ u64 bit(u64 x, s32 n) {
    return (x >> n) & 1;
}

/* Whether the animation is in the given state. */
static __inline__ s32 playing(Anim *anim, s32 state) {
    return anim->state == state;
}

/* Limits x to the range from low to high. */
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    x = x > high ? high : x;
    return x < low ? low : x;
}

extern void func_0050C368(Image *, Rect *);
extern void quad_corners_from_rect(PalPoint2D *, f32, f32, f32, f32);
extern void points2d_translate(PalPoint2D *points, s32 count, f32 x, f32 y);
extern void points2d_scale(PalPoint2D *points, s32 count, f32 x, f32 y);
extern void points2d_rotate(PalPoint2D *points, s32 count, f32 angle);
extern void gui_draw_scaled_quad(PalPoint2D *, GuiSpriteParams *);
extern s32 hud_group_find_element(s32, s32);

/* Sets the four corners of a rectangle. */
static __inline__ void set_quad(PalPoint2D *points, f32 x0, f32 y0, f32 x1, f32 y1) {
    quad_corners_from_rect(points, x0, y0, x1, y1);
}

/* Moves the four corners. */
static __inline__ void move_quad(PalPoint2D *points, f32 x, f32 y) {
    points2d_translate(points, 4, x, y);
}

/* Scales the four corners. */
static __inline__ void scale_quad(PalPoint2D *points, f32 x, f32 y) {
    points2d_scale(points, 4, x, y);
}

/* Turns the four corners round the origin. */
static __inline__ void turn_quad(PalPoint2D *points, f32 angle) {
    points2d_rotate(points, 4, angle);
}

/* Draws the sprite in the four corners. */
static __inline__ void draw_quad(PalPoint2D *points, GuiSpriteParams *sprite) {
    gui_draw_scaled_quad(points, sprite);
}

/* Draws an image of the menu: steps the fade of its animation, turns it, and draws it with its shadow. */
void ui_image_widget_draw(Image *image, s32 parent_rect, f32 alpha) {
    Rect rect;
    PalPoint2D quad[4];
    GuiSpriteParams sprite;

    if (image->anim != 0) {
        switch (image->state) {
        case 0:
            image->timer = 0;
            break;
        case 4:
            image->timer++;
            if (image->duration < image->timer) {
                image->timer = image->duration;
                image->state = 2;
            }
            alpha *= image->duration - image->timer;
            alpha /= image->duration;
            break;
        case 2:
            image->anim->type->set(image->anim, image->texture - 1);
            image->state = 3;
        case 3:
            image->timer = image->duration;
            if (playing(image->anim, 2)) {
                image->state = 1;
            }
            alpha = 0.0f;
            break;
        case 1:
            image->timer--;
            if (image->timer == 0) {
                image->state = 0;
                image->timer = 0;
            }
            alpha *= image->duration - image->timer;
            alpha /= image->duration;
            break;
        }
        if (alpha < 0.001f) {
            return;
        }
    }
    rect.x0 = 0.0f;
    rect.y0 = 0.0f;
    rect.x1 = 1.0f;
    rect.y1 = 1.0f;
    rect.f10 = 0;
    rect.f14 = 0;
    image->type->place(image, parent_rect, &rect, 1);
    func_0050C368(image, &rect);
    sprite.flags = 0;
    if (alpha < 0.999f) {
        sprite.flags = 2;
        sprite.alpha = clamp(alpha, 0.0f, 1.0f);
    }
    set_quad(quad, rect.x0, rect.y0, rect.x1, rect.y1);
    if (image->angle != 0.0f) {
        f32 x = rect.x0;
        f32 y = rect.y0;

        x += (rect.x1 - x) * 0.5f;
        y += (rect.y1 - y) * 0.5f;
        move_quad(quad, -x, -y);
        scale_quad(quad, 1.0f, 0.75000185f);
        turn_quad(quad, image->angle);
        scale_quad(quad, 1.0f, 1.33333f);
        move_quad(quad, x, y);
    }
    if (image->texture != 0) {
        if (image->anim != 0) {
            if (!playing(image->anim, 2) || !image->anim->type->frame(image->anim)) {
                return;
            }
            sprite.frame = image->anim->type->frame(image->anim);
            sprite.texture = 0;
            sprite.flags |= 1;
        } else {
            sprite.texture = hud_group_find_element(image->texture, image->bank);
            sprite.frame = 0;
            sprite.flags |= 1;
        }
    }
    if (bit(image->flags, 6)) {
        f32 x = image->shadow_x;
        f32 y = image->shadow_y;

        sprite.shadow_x = x;
        sprite.shadow_color = image->shadow_color;
        sprite.shadow_y = y;
        sprite.flags |= 4;
    }
    if (image->color1 != 0) {
        sprite.corner_colors[0] = image->color;
        sprite.corner_colors[1] = image->color1;
        sprite.corner_colors[2] = image->color2;
        sprite.corner_colors[3] = image->color3;
        sprite.flags |= 8;
    } else {
        u32 color = image->color;

        sprite.corner_colors[0] = sprite.corner_colors[1] = sprite.corner_colors[2] = sprite.corner_colors[3] = color;
        sprite.flags |= 8;
    }
    draw_quad(quad, &sprite);
}
