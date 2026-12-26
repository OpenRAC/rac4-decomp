#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    u8 *base;
    s16 count;
    s16 texture;
    s16 points;
    s16 colors;
    s16 faces;
    s16 pad1E;
} Strip;
typedef struct {
    s16 count;
    u16 flags;
    u8 pad4[0xC];
    Strip strips[1];
} Shell;

extern u32 *display_list_cursor;
extern s32 D_002209B8;
extern u8 sky_textured_shell_gif_tag[];
extern u8 sky_textured_shell_alternate_gif_tag[];
extern void func_004FE4A0(void);
extern void func_004FE4D8(void);
extern void sky_cull_clusters(Strip *, s32, u8 *);
extern void sky_load_transforms(void);
extern s32 sky_project_vertices(u8 *, u8 *, s32);
extern s32 sky_add_textured_triangles(s32, u8 *, u8 *, u8 *, s32);

/* Draws a textured sky shell: culls its strips into the scratchpad, then sends every one that is left, and marks the frame when a
   shell with flag 2 drew anything. */
void sky_draw_textured_strip_shell(Shell *shell) {
    Strip *strips;
    Strip *strip;
    u8 *hidden;
    s32 i;
    s32 alt;
    s32 drawn;
    s32 last;
    u32 size;

    if (shell->count != 0) {
        strips = shell->strips;
        func_004FE4A0();
        sky_cull_clusters(strips, shell->count, (u8 *)0x70003F00);
        sky_load_transforms();
        /* FAKEMATCH: the packet's 16 bytes as a variable that is set here and used behind the branch. It leaves no code, but in the first
         * scheduling its load takes the cycle that puts the load of the flags in front of the first load of `display_list_cursor`, as on the disc. */
        size = 16;
        hidden = (u8 *)0x70003F00;
        alt = (shell->flags >> 1) & 1;
        display_list_cursor[0] = 0x30000007;
        drawn = 0;
        display_list_cursor[2] = 0;
        display_list_cursor[3] = 0x50000007;
        if (alt) {
            display_list_cursor[1] = (u32)sky_textured_shell_alternate_gif_tag;
        } else {
            display_list_cursor[1] = (u32)sky_textured_shell_gif_tag;
        }
        last = -1;
        display_list_cursor += size / sizeof(u32);
        for (i = 0, strip = strips; i < *(s16 *)shell; i++, strip++, hidden++) {
            if (*hidden == 0) {
                u8 *base = strip->base;
                u8 *faces = base + strip->faces;
                u8 *points = base + strip->points;
                u8 *colors = base + strip->colors;
                if (sky_project_vertices(points, (u8 *)0x70000000, strip->count) == 0) {
                    drawn = 1;
                    last = sky_add_textured_triangles(strip->texture, faces, colors, (u8 *)0x70000000, last);
                }
            }
        }
        func_004FE4D8();
        if (alt && drawn) {
            D_002209B8 |= 4;
        }
    }
}
