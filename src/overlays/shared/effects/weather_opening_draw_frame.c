/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x54];
    s32 area_index;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *pvars;
} Type2;

typedef struct {
    s32 *cuboid_indices;
    u8 pad4[0x2C];
} Type3;

typedef struct {
    u8 pad0[0x40];
    Type3 f40[1];
} Type4;

typedef struct {
    vu0_q f0[8];
} Type5;

Type2 *weather_controller_moby = 0;
extern vu0_q D_003A0C10[];
vu0_q *weather_opening_quad_corners = D_003A0C10;
extern vu0_q *quad_corners;
extern Type4 *level_areas;
extern Type5 *level_cuboids;
extern s32 weather_opening_indices[];
extern void draw_buffers_submit_quad(void *, s32);

/* Places the four corners of an opening's frame at the box that belongs to it and draws the
   quad. */
void weather_opening_draw_frame(s32 index) {
    Type3 *row = (Type3 *)(weather_controller_moby->pvars->area_index * sizeof(Type3) + (u32)level_areas + 0x40);
    Type5 *box = &level_cuboids[row->cuboid_indices[weather_opening_indices[index]]];
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_corners[i] = vu0_turn_onto(weather_opening_quad_corners[i], box->f0, box->f0[3]);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}
