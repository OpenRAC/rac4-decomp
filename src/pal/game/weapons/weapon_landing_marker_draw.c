/* cflags: @divpad -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x25CC];
    s32 state;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 health;
    u8 pad2E24[0x2FEA - 0x2E24];
    u8 net_slot;
} Player;

typedef struct {
    vu0_q v[4];
    s32 color[4];
    f32 uv[4][2];
    u64 zero;
    u64 texture;
    u64 clamp;
    u64 alpha;
} Quad;

extern s32 game_state;
extern s32 game_frame_count;
extern s32 is_online_game;
extern s32 D_00221370;

/* The two colours of a mark without a table of its own. */
s32 weapon_landing_marker_colors[2] = {0x70F0F0B0, 0x50F0F0B0};

extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern u64 texture_cache_get_tex0(s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_wrap_floor(f32);
extern s32 map_selection_is_active_forward(s32);
extern Player *local_hero_get_pal(s32);
extern s32 hero_get_teleport_state_kind(Player *);

/* A time in 60 Hz frames as 50 Hz frames. A macro, because the disc has it for whole numbers (150) and for floats (150.33333). */
#define PAL_FRAMES(n) (((n) * 5 + 2) / 6)

/* A row of a matrix from its three numbers. */
static __inline__ vu0_q row_of(f32 x, f32 y, f32 z) {
    vu0_q xy = vu0_quad_floats(x, y);

    return vu0_join(xy, vu0_z_and_zero(z));
}

/* The four rows of a turn by three angles. A macro, because the calls of two turns share vf15. */
#define SET_TURN(m, angle, vf15)                                        \
    {                                                                   \
        f32 sc[2];                                                      \
        f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;                         \
        vu0_q x, y, z, lanes;                                           \
                                                                        \
        vu0_store_unit(&m[3]);                                          \
        lanes = vu0_call_c60_vf(angle[0], vf15);                        \
        sc[0] = sx = vec_x(lanes);                                      \
        sc[1] = cx = vec_x(__builtin_prot3w(lanes));                    \
        lanes = vu0_call_c60_vf(angle[1], vf15);                        \
        sc[0] = sy = vec_x(lanes);                                      \
        sc[1] = cy = vec_x(__builtin_prot3w(lanes));                    \
        lanes = vu0_call_c60_vf(angle[2], vf15);                        \
        sc[0] = sz = vec_x(lanes);                                      \
        sc[1] = cz = vec_x(__builtin_prot3w(lanes));                    \
        sxsy = sx * sy;                                                 \
        cxsy = cx * sy;                                                 \
        x = row_of(cy * cz, cy * sz, -sy);                              \
        y = row_of(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);  \
        z = row_of(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy); \
        m[0] = x;                                                       \
        m[1] = y;                                                       \
        m[2] = z;                                                       \
    }

/* A vector with its x and y squared. */
static __inline__ vu0_q square_xy(vu0_q v) {
    vu0_q r = v;

    __asm__("vmul.xy %0, %1, %1" : "=j"(r) : "j"(v), "0"(r));
    return r;
}

/* Draws the two spinning landing marks at a point: squares that face a direction, turned in opposite senses, in the colours of a
 * table. Nothing is drawn for a player in one of the listed states. The empty loop is the constructor of the square's corners. */
void weapon_landing_marker_draw(const vu0_q *position, const vu0_q *direction, const s32 *colors, s32 unused, Player *player, f32 scale) {
    Quad quad;
    vu0_q m[4];
    vu0_q spin[4];
    f32 angles[4];
    f32 turn[4];
    s32 i, n;

    if (player == 0)
        player = local_hero_get_pal(0);
    {
        s32 left;

        for (left = 3; left != -1; left--)
            ;
    }
    if (is_online_game == 0) {
        s32 state = player->state;

        if ((u32)(state - 0x17) < 2 || state == 0x1B || state == 0x19 || state == 0x1A || state == 0x71)
            return;
        if (hero_get_teleport_state_kind(player))
            return;
    }
    if (is_online_game == 1) {
        s32 state;

        if (player->health <= 0.0f)
            return;
        state = player->state;
        if (state == 0x17)
            return;
        if (state == 0x18)
            return;
        if (state == 0x19)
            return;
        if (state == 0x1A)
            return;
        if (map_selection_is_active_forward(player->net_slot))
            return;
    }
    if (game_state == 2)
        return;
    i = 0;
    do {
        f32 angle;
        s32 odd, texture;
        vu0_q rx, ry, rz, rw;
        vu0_q vf15;
        s32 acc;
        vu0_q minus, plus, one, other;
        vu0_q squares = square_xy(*direction);
        f32 y = vec_y(*direction);

        angles[0] = angle_add_pal(-math_atan2_pal(sqrt_asm(vec_x(squares) + vec_z(squares)), y), 1.5707964f);
        angles[1] = math_atan2_pal(vec_z(*direction), vec_x(*direction));
        angles[2] = 0.0f;
        angles[3] = 0.0f;
        turn[0] = 0.0f;
        angle = angle_wrap_floor((f32)(game_frame_count % PAL_FRAMES(180)) * 6.2831855f / PAL_FRAMES(180.0f));
        odd = i & 1;
        if ((u8)odd)
            angle = -angle;
        turn[1] = angle;
        turn[2] = 0.0f;
        turn[3] = 0.0f;
        SET_TURN(spin, turn, vf15);
        SET_TURN(m, angles, vf15);
        rx = m[0];
        ry = m[1];
        rz = m[2];
        rw = m[3];
        m[0] = vu0_turn4_row(spin[0], rx, ry, rz, rw, acc);
        m[1] = vu0_turn4_row(spin[1], rx, ry, rz, rw, acc);
        m[2] = vu0_turn4_row(spin[2], rx, ry, rz, rw, acc);
        m[3] = vu0_turn4_row(spin[3], rx, ry, rz, rw, acc);
        m[3] = *position;
        if (colors == 0) {
            for (n = 3; n >= 0; n--)
                quad.color[n] = weapon_landing_marker_colors[i];
        } else {
            s32 *p = quad.color;

            for (n = 3; n >= 0; n--)
                *p++ = colors[i];
        }
        texture = !(i & 1) ? 1 : 2;
        __asm__("" : : "l"(acc)); /* FAKEMATCH: no instruction; the disc keeps the three ACC steps of the fourth row though its store is dead, so ACC was live behind the row; without a reader flow deletes them. */
        quad.texture = texture_cache_get_tex0(texture, 1);
        minus = vu0_pair_const_q(0xBF800000, 0);
        one = vu0_pair_const_q(0x3F800000, 0x3F800000);
        plus = vu0_pair_const_q(0x3F800000, 0);
        other = vu0_pair_const_q(0xBF800000, 0x3F800000);
        quad.clamp = 0xFF9000000260;
        quad.alpha = 0x8000000044;
        quad.zero = 0;
        quad.v[0] = vu0_join(minus, one);
        quad.v[1] = vu0_join(plus, one);
        quad.v[2] = vu0_join(minus, other);
        quad.v[3] = vu0_join(plus, other);
        quad.v[0] = vu0_scale_xyz(quad.v[0], vu0_float_x(scale));
        quad.v[1] = vu0_scale_xyz(quad.v[1], vu0_float_x(scale));
        quad.v[2] = vu0_scale_xyz(quad.v[2], vu0_float_x(scale));
        quad.v[3] = vu0_scale_xyz(quad.v[3], vu0_float_x(scale));
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 1.0f;
        quad.uv[1][0] = 1.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 0.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 0.0f;
        gfx_draw_textured_quad(&D_00221370, &quad, m, 1);
    } while (++i < 2);
}
