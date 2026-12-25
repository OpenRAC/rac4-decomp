/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
/* PAL near miss. BYTES 20/1860 (6 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00501590 nonmatching/pal/shared/func_L01_00501590.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 time;
    s32 slow;
    s32 kind;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q up;
    u8 pad10[0x460];
} ViewAxis;

typedef struct {
    f32 u;
    f32 v;
} TexPoint;

/* A place in the texture; it is passed as one doubleword. */
typedef union {
    TexPoint point;
    struct {
        u32 low;
        u32 high;
    } words;
} Centre;

extern s32 D_0021DE24;
extern vu0_q *D_L00_00222350;
extern s32 *D_L00_00222354;
extern void *D_L00_00222358;
extern vu0_q D_L00_0022CAC0[];
extern ViewAxis D_L01_00230550[];
extern s32 D_L01_003BDD98[];
extern vu0_q D_003CFFF0[];
extern u8 D_004B1210[];
s32 D_L01_00222720[4] = {0, 2, 5, 8};
f32 D_L01_00222730[4] = {1.0f, 1.5f, 0.5f, 0.2f};
s32 D_L01_00222740[4] = {128, 192, 128, 0};
f32 D_L01_00222750[4] = {0.3f, 0.4f, 0.2f, 0.0f};
extern Centre D_L01_00222768[];
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(void *, const void *, u32);
extern s32 func_00454480(s32, s32, f32);
extern f32 func_00472F70(void);
extern s32 func_00475F88(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L01_00552C00(void *, u64, s32, void *, f32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return D_003CFFF0[index];
}

/* A corner turned by the four rows of a sheet. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = r[0];
}

/* The rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q origin) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = origin;
}

/* Puts the corners of a sheet that faces the camera, a unit in front of a place. */
static __inline__ void place_sheet(const vu0_q *at, f32 width, f32 height) {
    vu0_q m[4];
    vu0_q *rows = m;
    vu0_q *unit;
    vu0_q place, way, back, front, side, top;
    s32 i, acc;

    place = *at;
    way = vu0_sub_xyz(D_L00_0022CAC0[0], place);
    front = vu0_copy(way);
    side = vu0_cross_xyz(front, D_L01_00230550[D_0021DE24].up, front);
    top = vu0_cross_acc(side, front, side, acc);
    side = vu0_resize_at_acc(&side, width, &acc);
    top = vu0_resize_at_acc(&top, height, &acc);
    unit = &back;
    *unit = way;
    vu0_normalize(unit);
    set_rows(rows, front, side, top, vu0_set_w(vu0_add_xyz(back, *at), vu0_w_const(0x3F80)));
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&D_L00_00222350[i], corner(i), row[0], row);
    }
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_L00_00222354[0] = color;
    D_L00_00222354[1] = color;
    D_L00_00222354[2] = color;
    D_L00_00222354[3] = color;
}

/* Both words of a place in the texture in one register. */
static __inline__ u64 centre_words(Centre centre) {
    return ((u64)centre.words.high << 32) | centre.words.low;
}

/* Turns the texture of the sheet about a point. */
static __inline__ void turn_texture(void *sheet, Centre centre, f32 angle) {
    func_L01_00552C00(sheet, centre_words(centre), 4, D_L00_00222358, angle);
}

/* Draws a flash that fades, with a spark on it in its first frames. */
void func_L01_00501590(Moby *moby) {
    Vars *vars = moby->vars;
    s32 color = D_L01_003BDD98[vars->kind];
    s32 shade;
    f32 fade;

    func_0044D960(&D_L00_00222350, 0, 2, 1);
    func_00453F30(D_L00_00222358, entry(D_004B1210, 3), 0x20);
    if (vars->slow != 0) {
        fade = (f32)vars->time / 42.0f;
    } else {
        fade = (f32)vars->time / 17.0f;
    }
    shade = func_00454480(color | 0x80000000, color, fade);
    func_0044DBE0(&D_L00_00222350, 11);
    set_colors(shade);
    place_sheet(&moby->position, 0.4f, 0.6f);
    func_0044E158(&D_L00_00222350, 1);
    if (vars->time < D_L01_00222720[3]) {
        Centre centre = D_L01_00222768[0];
        f32 size, width, height;
        s32 i, alpha;

        for (i = 1; i < 4; i++) {
            if (vars->time < D_L01_00222720[i]) {
                break;
            }
        }
        fade = (f32)(vars->time - D_L01_00222720[i - 1]) / (f32)(D_L01_00222720[i] - D_L01_00222720[i - 1]);
        size = func_00475FB0(D_L01_00222730[i - 1], D_L01_00222730[i], fade);
        height = size * 1.2f;
        width = size * 0.9f;
        alpha = func_00475F88(D_L01_00222740[i - 1], D_L01_00222740[i], fade);
        shade = func_00454480(color, 0xC0C0C0, func_00475FB0(D_L01_00222750[i - 1], D_L01_00222750[i], fade)) | (alpha << 24);
        func_0044DBE0(&D_L00_00222350, 0x31);
        set_colors(shade);
        place_sheet(&moby->position, width, height);
        turn_texture(&D_L00_00222350, centre, func_00472F70());
        func_0044E158(&D_L00_00222350, 1);
    }
}
