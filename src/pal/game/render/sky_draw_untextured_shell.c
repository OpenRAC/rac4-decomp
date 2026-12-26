#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct SkyCluster {
    u8 pad0[0x10];
    u8 *data;
    s16 vertex_count;
    s16 triangle_count;
    s16 vertex_offset;
    s16 x1A;
    s16 triangle_offset;
    u8 pad1E[2];
} SkyCluster;

typedef struct Hdr {
    s16 n;
    u8 pad2[0xE];
    SkyCluster e[1];
} Hdr;

typedef struct Dat {
    s32 x0;
} Dat;

extern u32 *display_list_cursor;
extern u8 sky_untextured_shell_gif_tag[];
typedef struct VramLayout { s32 x0; s32 x4; s32 depth_buffer_address; } VramLayout;
extern VramLayout vram_layout_pal[];

extern void func_004FF510(void);
extern void func_004FF548(void);
extern void sky_cull_clusters(SkyCluster *e, s32 n, u8 *flags);
extern void sky_load_transforms(void);
extern s32 sky_project_vertices(u8 *a, void *b, s32 c);
extern void sky_add_untextured_triangles(s32 a, u8 *b, u8 *c, void *d);
extern void gs_add_register_write(s32 a, u64 b, s32 c);

/* Culls the clusters of a sky shell and draws the visible ones without a texture, in vertex
   colors only, then restores two GS registers. */
void sky_draw_untextured_shell(Hdr *shell) {
    SkyCluster *cluster;
    u8 *hidden;
    u8 *a;
    u8 *b;
    u8 *c;
    s32 i;

    if (shell->n == 0) {
        return;
    }
    func_004FF510();
    sky_cull_clusters(shell->e, shell->n, (u8 *)0x70003F00);
    sky_load_transforms();
    cluster = shell->e;
    hidden = (u8 *)0x70003F00;
    display_list_cursor[0] = 0x30000007;
    display_list_cursor[1] = (u32)sky_untextured_shell_gif_tag;
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0x50000007;
    display_list_cursor += 4;
    for (i = 0; i < *(s16 *)shell; i++, cluster++, hidden++) {
        if (*hidden == 0) {
            b = cluster->data + cluster->triangle_offset;
            a = cluster->data + cluster->vertex_offset;
            c = cluster->data + cluster->x1A;
            if (sky_project_vertices(a, (void *)0x70000000, cluster->vertex_count) == 0) {
                sky_add_untextured_triangles(shell->e[i].triangle_count, b, c, (void *)0x70000000);
            }
        }
    }
    func_004FF548();
    gs_add_register_write(0x47, 0x3180B, 0);
    gs_add_register_write(0x4E, (u64)(vram_layout_pal[0].depth_buffer_address >> 13) | 0x1000000 | ((u64)0x8000 << 17), 0);
}
