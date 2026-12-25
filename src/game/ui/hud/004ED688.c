#include "common.h"
#include "names/game.h"
typedef struct {
    u8 unknown[8];
    s16 item;
    s16 slot;
} D_00327A60_t;
extern D_00327A60_t D_00327A60[];
typedef struct {
    u8 unknown0[0xD];
    u8 allowed[10];
    u8 unknown17[5];
    u16 texture;
    u8 unknown1E[0x1A];
} ModeDefinition;
extern const ModeDefinition *func_00549AE8(s32);

typedef struct {
    f32 vertices[8];
    ModeDefinition definition;
} MenuIcon;

extern s32 D_00221270;

extern void quad_corners_from_rect(f32 *, f32, f32, f32, f32);
extern void func_0044B680(const f32 *, u32, u64);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern s32 func_0045EB60(s32, s32);
extern s64 func_0045EC28(s32);
extern s32 func_0054A268(s32 item, s32 slot);

/* Draws the icon of the previewed item's next level in a fixed rectangle. */
void func_004ED688(void)
{
    MenuIcon icon;
    s64 texture;

    icon.definition = *func_00549AE8(func_0054A268(D_00327A60[0].item, D_00327A60[0].slot + 1));
    quad_corners_from_rect(icon.vertices, 390.0f, 345.0f, 430.0f, 385.0f);
    texture = func_0045EC28(func_0045EB60(icon.definition.texture, 0));
    gs_set_blend_mode(&D_00221270, 2, 1, 1);
    func_0044B680(icon.vertices, 0xAAAAAAAA, texture);
}
