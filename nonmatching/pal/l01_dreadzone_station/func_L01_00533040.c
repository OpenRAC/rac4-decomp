/* cflags: -G16 @divpad -mvu0-use-vf0-vf12 */
/* PAL near miss. SIZE ours 1780 / disc 1800.
 * Check: python3 tools/check_func.py --version pal func_L01_00533040 nonmatching/pal/l01_dreadzone_station/func_L01_00533040.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q velocity;
    f32 f20;
    f32 f24;
    u8 pad28[4];
    f32 f2C;
    s32 frames;
    s32 frame;
    u8 pad38[4];
    s32 left;
    s32 life;
    void *owner;
    u8 pad48[8];
} Piece;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x70];
    s32 state;
    s32 timer;
} Arena;

/* The square being drawn: its corners, their colours and their places in the texture. */
typedef struct {
    vu0_q *corners;
    s32 *colors;
    f32 (*texcoords)[2];
} DrawContext;

extern s32 D_002204F8;
extern s32 D_0021DE40;
extern DrawContext D_00222C10;
extern Piece D_0022D610[128];
extern vu0_q D_002302C0[5];
extern Arena D_0023F700;
extern const vu0_q D_003AC880[];
extern const u8 D_003AC8C0[];

extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(void *, const void *, s32);
extern s32 func_00454480(s32, s32, f32);
extern void func_004FCAC8(vu0_q pos, f32 radius, s32 color, s32 alpha, f32 f13, s32 a3, s32 a4, f32 depth);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Gives the four corners one colour. */
static __inline__ void set_colors(s32 color) {
    D_00222C10.colors[0] = color;
    D_00222C10.colors[1] = color;
    D_00222C10.colors[2] = color;
    D_00222C10.colors[3] = color;
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* A matrix from three rows, one unit in front of a point. */
static __inline__ void place(vu0_q *m, const vu0_q *position, const vu0_q *rows, vu0_q size) {
    vu0_q x = rows[0];
    vu0_q y = vu0_scale_xyz(rows[1], size);
    vu0_q z = vu0_scale_xyz(rows[2], size);
    vu0_q front = x, middle;

    vu0_normalize(&front);
    middle = vu0_add_xyz(front, *position);
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = vu0_set_w(middle, vu0_w_bits(0x3F800000));
}

/* A point moved by a vector. */
static __inline__ vu0_q moved(vu0_q point, vu0_q way) {
    vu0_q r = vu0_add_xyz(point, way);

    return r;
}

/* Draws the pieces of an object, a flash over the whole screen and a square behind the object. */
void func_L01_00533040(Moby *moby) {
    vu0_q m[4];
    vu0_q one, size, center, side, up;
    Piece *pieces;
    vu0_q at;
    f32 shift;
    s32 i, j, k, color, timer;
    const vu0_q *position, *view;
    const f32 (*uv)[2];

    pieces = D_0022D610;
    for (i = 0; i < 128; i++) {
        Piece *piece = &pieces[i];

        if (piece->owner == moby) {
            at = moved(piece->position, moby->position);
            if (D_0023F700.state == 0x16) {
                func_004FCAC8(at, piece->f20, 0xFF204020, piece->frame, piece->f2C, 0x31, 2, 0.001f);
                func_004FCAC8(at, piece->f24, 0xFF204020, piece->frame >> 1, piece->f2C, 0x31, 2, 0.001f);
            }
            if (D_0023F700.state == 0x17) {
                func_004FCAC8(at, piece->f20, 0xFFFF8040, piece->frame, piece->f2C, 0x31, 2, 0.001f);
                func_004FCAC8(at, piece->f24, 0xFFFF8040, piece->frame >> 1, piece->f2C, 0x31, 2, 0.001f);
            }
            if (D_0023F700.state == 0x18) {
                func_004FCAC8(at, piece->f20, 0xFF20AAFF, piece->frame, piece->f2C, 0x31, 2, 0.001f);
                func_004FCAC8(at, piece->f24, 0xFF20AAFF, piece->frame >> 1, piece->f2C, 0x31, 2, 0.001f);
            }
            if (D_0023F700.state == 0x19) {
                func_004FCAC8(at, piece->f20, 0xFFFFFFFF, piece->frame, piece->f2C, 0x31, 2, 0.001f);
                func_004FCAC8(at, piece->f24, 0xFFFFFFFF, piece->frame >> 1, piece->f2C, 0x31, 2, 0.001f);
            }
        }
    }
    color = 0x10101;
    timer = D_0023F700.timer - 0x4B;
    timer = timer < 0 ? -timer : timer;
    if (timer < 0x2A) {
        color = func_00454480(0x80010101, 0xFF010101, (50.0f - (f32)timer) / 42.0f);
    }
    position = &moby->position;
    one = vu0_const_x(0x3F800000);
    view = &D_002302C0[2];
    center = vu0_scale_xyz(view[0], one);
    center = vu0_add_xyz(D_002302C0[0], center);
    side = vu0_scale_xyz(view[1], one);
    up = vu0_scale_xyz(view[2], one);
    D_002204F8 |= 1;
    D_00222C10.corners[0] = vu0_sub_xyz(vu0_add_xyz(center, side), up);
    side = vu0_scale_xyz(view[1], one);
    up = vu0_scale_xyz(view[2], one);
    D_00222C10.corners[1] = vu0_add_xyz(vu0_add_xyz(center, side), up);
    side = vu0_scale_xyz(view[1], one);
    up = vu0_scale_xyz(view[2], one);
    D_00222C10.corners[2] = vu0_sub_xyz(vu0_sub_xyz(center, side), up);
    side = vu0_scale_xyz(view[1], one);
    up = vu0_scale_xyz(view[2], one);
    D_00222C10.corners[3] = vu0_add_xyz(vu0_sub_xyz(center, side), up);
    uv = (const f32 (*)[2])entry(D_003AC8C0, 3);
    func_00453F30(D_00222C10.texcoords, uv, 0x20);
    set_colors(color);
    func_0044DBE0(&D_00222C10, 0x16);
    func_0044D960(&D_00222C10, 1, 1, 1);
    func_0044E158(&D_00222C10, 1);
    shift = (f32)(D_0021DE40 % 60) / 60.0f;
    for (j = 0; j < 4; j++) {
        D_00222C10.texcoords[j][0] = uv[j][0] * 10.0f + shift;
        D_00222C10.texcoords[j][1] = uv[j][1] * 10.0f + 0.0f;
    }
    if (D_0023F700.state == 0x16) {
        set_colors(0x20204020);
    }
    if (D_0023F700.state == 0x17) {
        set_colors(0x20804020);
    }
    if (D_0023F700.state == 0x18) {
        set_colors(0x15104080);
    }
    if (D_0023F700.state == 0x19) {
        set_colors(0x20404040);
    }
    func_0044DBE0(&D_00222C10, 0x20);
    func_0044D960(&D_00222C10, 0, 1, 1);
    size = vu0_const_x(0x41A00000);
    place(m, position, &D_002302C0[2], size);
    for (k = 0; k < 4; k++) {
        transform(&D_00222C10.corners[k], &D_003AC880[k], m);
    }
    func_0044E158(&D_00222C10, 1);
}
