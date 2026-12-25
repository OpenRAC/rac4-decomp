/* cflags: @divpad -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct { vu0_q a, b; } CamPair;
typedef struct { vu0_q a, b, m[3]; } Cam;
typedef struct { vu0_q r[4]; } Mat;

typedef struct {
    vu0_q q0;
    vu0_q q10;
    vu0_q q20;
    vu0_q q30;
    s32 state;        /* 0x40 */
    s32 f44;
    u8 pad48[0x54 - 0x48];
    s32 f54;
    s32 step;         /* 0x58 */
    s32 frames;       /* 0x5C */
    s32 delay;        /* 0x60 */
    u8 pad64[0x68 - 0x64];
    s32 f68;
    f32 f6C;
    s32 f70;
    u8 pad74[0x7C - 0x74];
    s16 hide;         /* 0x7C */
    s16 f7E;
    s32 f80;
    s16 result;       /* 0x84 */
    u8 pad86[0x8C - 0x86];
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
} Type1;

typedef struct { u8 pad0[8]; s32 f8; u8 pad0C[4]; s32 f10; u8 pad14[0x1C4 - 0x14]; s32 f1C4; u8 pad1C8[4]; s32 f1CC; } Type2;
typedef struct { u8 pad0[0x100]; u8 f100[0x40]; u8 pad140[8]; f32 f148; f32 f14C; u8 pad150[0x1A4 - 0x150]; s32 f1A4; u8 pad1A8[0x1C0 - 0x1A8]; s32 f1C0; s32 f1C4; } Type3;
typedef struct Type4 Type4;
struct Type4 { u8 pad0[0xA8]; void (*fA8)(Type4 *); u8 padAC[0x10]; s16 fBC; u8 padBE[0x100 - 0xBE]; };

extern Type1 D_00239660;
extern Type2 D_00171948;
extern Type3 *D_0021DDCC;
extern u8 D_00171DF5[];
extern s32 D_00171B2C[];
extern void func_0045C610(void);
extern s32 D_00221324;
extern u8 D_00221520;
extern s32 D_00221328;
extern u8 D_0021EE18;
extern u8 D_0021EE19;
extern u8 D_0021FB95;
extern u8 D_002213E0;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_0021EDB8;
extern s32 D_0021DE10;
extern s32 D_0021DE6C;
extern s32 D_0021DE80;
extern s32 *D_0021DDA4;
extern u8 D_0021DD2C;
extern f32 D_002212C0[2];
extern Cam D_00229BC0;
extern vu0_q D_00229BE0[3];
extern f32 func_00475AD0(f32 *, f32 *, f32, f32, f32, f32);
extern void func_0045BFA0(f32 *, s32);
extern void func_0045C3A0(f32 *);
extern void func_0045C4C8(vu0_q *);
extern vu0_q func_004FE080(vu0_q, f32);
extern vu0_q func_004FE228(vu0_q, vu0_q, f32);
extern void func_00476D60(vu0_q *, vu0_q *);
extern Type4 *D_002213F4;
extern Type4 *D_0022140C;

extern s32 func_004E0858(void);
extern s32 func_0049F010(s32);
extern char *func_0045E038(s32);
extern void func_0049E790(s32, char *, void (*)(void), s32, f32, s32, s32, s32);
extern void func_00505AD8(s32);
extern void func_004968E8(void);
extern void func_00496928(s32);
extern void func_004E5550(void);
extern void func_004494E8(s32, s32);
extern s32 func_0047F768(s32, s32);
extern s32 func_00465C08(void);
extern void func_00465F10(s32);
extern s32 func_00496308(void);
extern void func_00465DF8(s32);
extern s32 func_00465E80(s32);
extern void func_00464AF8(s32);
extern void func_004661D8(void);
extern void func_0045C580(void);
extern void func_004598E8(void);
extern void func_004E21D8(s32, s32, s32);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern void func_0047F548(s32);
extern void func_0045D168(void);
extern void func_0053C8F8(s32);
extern void func_0043D4C0(void);
extern void func_0045C630(s32);

/* The numbers of a text box. */
typedef struct Box {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} Box;

extern void func_00449BF8(s32, s32, s32, s32);
extern void func_00448C68(s32);
extern void func_004E7990(s32, u64, s32);
extern char *func_0045E080(s32);
extern char *func_0011AFC8(char *, char *, s32);
extern void *func_0011A518(void *, s32, s32);
extern void func_00454350(s32);
extern void func_00438C88(void);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_0044ABC0(s32, s32, s32, s32, s32, s32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_004572E0(s32, s32, u64, char *, s32);
extern void func_004576A0(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00469618(Box *, s32, void *, s32, s32, s32, s32, char *, char *, s32);
extern void func_00448D98(void);

extern s32 D_0021EDC8;
extern s32 D_001D3F40[];
extern u8 D_0021FB94;
extern f32 D_00221EA0;
extern s32 D_00221E9C;

/* The words and the flag of the overlay and its state; two numbers and two colours that no function reads; how far the
 * camera stays from the focus, how fast it circles, and the turn rate of its roll. In the order of the disc: the strings
 * of func_00459C00 and the zero of func_0045A7F0 follow behind them. */
char *D_0021ED10 = 0;
char *D_0021ED14 = 0;
char *D_0021ED18 = 0;
u8 D_0021ED1C = 0;
s32 D_0021ED20 = 0;
s32 D_0021ED24 = 0x73;
s32 D_0021ED28 = 0x82;
s32 D_0021ED2C = 0xFFA888;
s32 D_0021ED30 = 0x80FFA888;
s32 D_0021ED34 = 0x7D;
f32 D_0021ED38 = 40.0f;
f32 D_0021ED3C = 40.0f;

/* Draws the overlay of the current mode: message boxes with their button prompts, the yes or no prompt and the
   progress messages. Draws nothing while the blank-frame counter runs. The widescreen test adds nothing to the box
   height either way; the disc still loads the flag for it. */
void func_00459C00(void)
{
    char text_buffer[0x200];
    Box box;
    Box message_box;
    Box choice_box;
    char progress_text[0x100];
    Box *box_ptr;

    if (D_00239660.f7E == 0 && D_0021EDC8 == 0) {
        func_00449BF8(0, 0, 0, 0x30);
    }
    if (D_00239660.hide != 0) {
        return;
    }
    func_00448C68(0);
    func_004E7990(0x42, 0x8000000044UL, 0);
    func_004E7990(0x47, 0x5360B, 0);
    switch (D_00239660.state) {
    case 4: {
        u8 *s = (u8 *)0x70000000;
        u8 *p;
        s32 id;
        char *prompt;
        if (D_00239660.frames <= 0) break;
        func_0011AFC8((char *)s, func_0045E080(0x194), 0x400);
        p = s;
        while (*p >= 2) p++;
        while (*p == 1) { *p = 0; p++; }
        id = D_00239660.f44 ? 0 : 0x2F12;
        func_0011A518(&message_box, 0, 0x1C);
        message_box.f2 = D_001D3F40[1];
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        prompt = id ? func_0045E080(id) : 0;
        func_00454350(0);
        func_00469618(&box, 0x80D6CBBE, p, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 5: {
        char *t;
        s32 id;
        char *prompt;
        if (D_00239660.frames <= 0) break;
        t = func_0045E080(D_00239660.f80 ? 0x1B3 : 0x1B2);
        id = D_00239660.f44 ? 0 : 0x2F12;
        func_0011A518(&choice_box, 0, 0x1C);
        choice_box.f2 = D_001D3F40[1];
        choice_box.f4 = 0x4C;
        choice_box.f6 = 0x1B4;
        choice_box.f8 = 0x100;
        choice_box.fA = 0x68;
        choice_box.f10 = 0x10;
        choice_box.f12 = 1;
        box = choice_box;
        prompt = id ? func_0045E080(id) : 0;
        func_00454350(0);
        func_00469618(&box, 0x80D6CBBE, t, 1, 1, -1, 0, prompt, 0, 0);
        break;
    }
    case 1: {
        s32 ok, prompt_id, second_prompt_id;
        char *text;
        char *first_prompt;
        char *second_prompt;
        ok = 1;
        if (D_00239660.frames <= 0) break;
        prompt_id = 0;
        second_prompt_id = 0;
        text = "";
        func_00438C88();
        switch (func_00465C08()) {
        case 8:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_0045E080(0x1A3);
            break;
        case 14:
            if (D_002213E0) {
                if (D_0021EDD4 == 0) {
                    text = func_0045E080(0x195);
                }
                prompt_id = D_0021EDD4 == 1 ? 0x11E8 : 0x197;
                break;
            }
        case 15:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            text = func_0045E080(0x19F);
            break;
        case 31:
            prompt_id = 0x8E3;
            second_prompt_id = 0x8DF;
            if (D_0021EDD4 == 1) {
                text = func_0045E080(0x11E9);
            } else {
                text = func_0045E080(0x1A8);
            }
            break;
        case 12:
            text = func_0045E080(0x1AF);
            break;
        case 9: case 10:
            text = func_0045E080(0x1AD);
            break;
        case 16: case 17:
            text = func_0045E080(0x1AE);
            break;
        case 25: case 29:
            if (D_0021EDD4 == 0) {
                text = func_0045E080(0x1AB);
            }
            if (D_0021FB94) {
                text = func_0045E038(0x1EBB);
            } else {
                text = func_0045E080(0x1AB);
            }
            break;
        case 23: case 30:
            text = func_0045E080(0x1AC);
            break;
        case 19:
            prompt_id = 0x2F12;
            text = func_0045E080(0x1B0);
            break;
        case 20:
            prompt_id = 0x2F12;
            text = func_0045E080(0x1B2);
            break;
        case 3:
            text = func_0045E080(0x194);
            prompt_id = D_00239660.f44 ? 0 : 0x2F12;
            break;
        case 21:
            if (D_002213E0) {
                text = func_0045E080(0x195);
                prompt_id = 0x11E8;
                if (D_0021EDD4 == 0) prompt_id = 0x197;
                break;
            }
            if (D_0021EE18) {
                char *fmt = "%s%c%c%s";
                text = func_0045E080(0x198);
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                func_0011D920(text_buffer, fmt, text, 1, 1, func_0045E080(0x19A));
                text = text_buffer;
                break;
            } else if (D_0021EDD4 == 0) {
                char *fmt = "%s%c%c%s";
                text = func_0045E080(0x198);
                prompt_id = 0x8E2;
                func_0011D920(text_buffer, fmt, text, 1, 1, func_0045E080(0x19A));
                text = text_buffer;
                break;
            } else {
                text = func_0045E080(0x198);
                prompt_id = 0x11E8;
                break;
            }
        case 24:
            if (D_0021EDD4 == 0) {
                text = func_0045E080(0x1B3);
            } else if (D_0021FB94) {
                text = func_0045E080(0x2EE4);
            } else {
                text = func_0045E080(0x1B2);
            }
            prompt_id = 0x2F12;
            break;
        case 22:
            prompt_id = 0x2F12;
            text = func_0045E080(0x1B1);
            break;
        case 27: {
            char *fmt = "%s%c%c%s";
            text = func_0045E080(0x1A1);
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            func_0011D920(text_buffer, fmt, text, 1, 1, func_0045E080(0x11E8));
            text = text_buffer;
            break;
        }
        case 26:
            prompt_id = 0x8E2;
            second_prompt_id = 0x8DF;
            text = func_0045E080(0x1A5);
            break;
        case 4: case 5: case 6:
            if (D_0021EE18 && !D_002213E0) {
                prompt_id = 0x8E2;
                second_prompt_id = 0x8DF;
                text = func_0045E080(0x19B);
                break;
            }
            if (D_0021EE19) {
                prompt_id = 0x8E2;
                text = func_0045E080(0x19B);
                break;
            }
            if (D_002213E0) {
                text = func_0045E080(0x195);
                prompt_id = 0x11E8;
                if (D_0021EDD4 == 0) prompt_id = 0x197;
                break;
            }
            prompt_id = 0x197;
            text = func_0045E080(0x19D);
            if (D_0021EDD4) {
                prompt_id = 0x254;
                second_prompt_id = 0x194A;
            }
            break;
        case 7:
            text = func_0045E080(0x195);
            prompt_id = 0x11E8;
            if (D_0021EDD4 == 0) prompt_id = 0x197;
            break;
        default:
            ok = 0;
            break;
        }
        if (!ok) break;
        func_0011A518(&message_box, 0, 0x1C);
        message_box.f2 = D_001D3F40[1];
        message_box.f4 = 0x4C;
        message_box.f6 = 0x1B4;
        message_box.f8 = 0x100;
        message_box.fA = 0x68;
        message_box.f10 = 0x10;
        message_box.f12 = 1;
        box = message_box;
        first_prompt = prompt_id ? func_0045E080(prompt_id) : 0;
        second_prompt = second_prompt_id ? func_0045E080(second_prompt_id) : 0;
        func_00454350(0);
        func_00469618(&box, 0x80D6CBBE, text, 1, 1, -1, 0, first_prompt, second_prompt, 0);
        break;
    }
    case 3: {
        f32 t;
        s32 col;
        s32 color;
        t = 1.0f - (f32)D_00239660.f44 / 30.0f;
        func_0044ABC0(0x64, 0x12C, 0x60, 0x1A0, (s32)(t * 80.0f), 0x40404);
        color = func_00453C68(0x20FFFF, 0x8020FFFF, t);
        switch (D_00239660.step) {
        case 0:
        case 1:
            col = color;
            func_004572E0(0xCA, 0x118, col, func_0045E080(0x8E2), -1);
            func_004572E0(0x135, 0x118, col, func_0045E080(0x8DF), -1);
            break;
        case 2:
            col = color;
            func_004572E0(0xCA, 0x118, col, func_0045E080(0x8E2), -1);
            func_004572E0(0x135, 0x118, col, func_0045E080(0x8DF), -1);
            break;
        case 3:
            col = color;
            func_004572E0(0x100, 0x118, col, func_0045E080(0x2F12), -1);
            break;
        }
        break;
    }
    case 8: {
        s32 v;
        Box *screen_box;
        char *a, *b, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221EA0 * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        screen_box = &box;
        func_004576A0(screen_box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_0021ED10) == 0) a = func_0045E080(0x8E2);
        if ((b = D_0021ED14) == 0) b = func_0045E080(0x8DF);
        if ((c = D_0021ED18) == 0) c = func_0045E080(0x17C);
        func_00454350(0);
        func_00469618(screen_box, 0x80F0F0F0, c, 1, 1, -1, 0, a, b, D_0021ED1C);
        break;
    }
    case 9: {
        s32 v;
        char *a, *c;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221EA0 * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        box_ptr = &box;
        func_004576A0(box_ptr, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        if ((a = D_0021ED10) == 0) a = func_0045E080(0x8E2);
        if ((c = D_0021ED18) == 0) c = func_0045E080(0x17C);
        func_00454350(0);
        func_00469618(box_ptr, 0x80F0F0F0, c, 1, 1, -1, 0, a, 0, D_0021ED1C);
        break;
    }
    case 10: {
        s32 v;
        char *left, *right;
        { f32 z0 = 0.0f, z1 = 0.0f; v = (s32)(D_00221EA0 * 100.0f + 0.5f + (D_00221E9C == 1 ? z0 : z1)); }
        func_004576A0(&box, 0xF0, 0x1E0, 0x4C, 0x1B4, 0x100, v, 0x10, 3);
        switch (D_00239660.step) {
        case 0:
            break;
        case 1: {
            left = func_0045E080(0x2F12);
            right = func_0045E080(0x8C1);
            func_0011D920(progress_text, func_0045E080(0x50A), 0xF);
            func_00454350(0);
            func_00469618(&box, 0x80D6CBBE, progress_text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        case 2:
            break;
        case 3: {
            char *t1, *first_prompt, *second_prompt;
            char *fmt = "%s %s %d %s";
            char *text = progress_text;
            D_00239660.delay = D_00239660.frames / 60 + 1;
            t1 = func_0045E080(0x511);
            first_prompt = func_0045E080(0x512);
            second_prompt = func_0045E080(0x513);
            func_0011D920(text, fmt, t1, first_prompt, D_00239660.delay, second_prompt);
            left = func_0045E080(0x8E3);
            right = func_0045E080(0x8DF);
            func_00454350(0);
            func_00469618(&box, 0x80D6CBBE, text, 1, 1, -1, 0, left, right, 0);
            break;
        }
        }
        break;
    }
    case 2: case 6: case 7:
        break;
    }
    func_00448D98();
}

/* The matrix that turns the other way: the three rows of m as columns. */
static __inline__ void transpose(Mat *d, const vu0_q *m) {
    d->r[0] = m[0];
    d->r[1] = m[1];
    d->r[2] = m[2];
    d->r[3] = vu0_axis_w();
    vu0_transpose(d->r, d->r);
}

/* The length of a vector in the x lane. */
static __inline__ vu0_q length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_sqrt(vu0_sum_acc(vu0_square(v), vu0_ones(), acc), saved);
}

/* Whether a vector has neither y nor z. */
static __inline__ s32 is_zero_yz(vu0_q v) {
    s32 zero = vec_y(v) == 0.0f && vec_z(v) == 0.0f;
    return (u8)zero;
}

/* Whether a is less than b. */
static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

/* Limits a vector to a length, in place. */
static __inline__ void to_length(vu0_q *v, f32 length) {
    *v = vu0_from_quad(func_004FE080(*v, length));
}

/* Scales a vector, in place. */
static __inline__ void scale_by(vu0_q *v, vu0_q s) {
    *v = vu0_scale_xyz(*v, s);
}

/* A quaternion from its four numbers. */
static __inline__ vu0_q make(f32 x, f32 y, f32 z, f32 w) {
    return vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, w));
}

/* The quaternion of three turns from the sine and cosine of each half angle. */
static __inline__ vu0_q quat_of(vu0_q a, vu0_q b, vu0_q c, f32 *sc) {
    f32 sx, cx, sy, cy, sz, cz;
    f32 sxcz, cxsz, cxcz, sxsz;

    vu0_lanes_xy(a, sc);
    sx = sc[0];
    cx = sc[1];
    vu0_lanes_xy(b, sc);
    sy = sc[0];
    cy = sc[1];
    vu0_lanes_xy(c, sc);
    sz = sc[0];
    cz = sc[1];
    sxcz = sx * cz;
    cxcz = cx * cz;
    cxsz = cx * sz;
    sxsz = sx * sz;
    return make(cy * sxcz - sy * cxsz, cy * sxsz + sy * cxcz, cy * cxsz - sy * sxcz, -(cy * cxcz + sy * sxsz));
}

/* The quaternion of three angles. A macro, because the calls of two of them share vf15 and acc. */
#define euler_quat(angle)                                          \
    __extension__({                                                \
        const f32 *angle_ = (angle);                               \
        f32 x_ = angle_[0], y_ = angle_[1], z_ = angle_[2];        \
        vu0_q a_ = vu0_c60_out_acc(x_ * 0.5f, vf15, acc);          \
        vu0_q b_ = vu0_c60_out_acc(y_ * 0.5f, vf15, acc);          \
        vu0_q c_ = vu0_c60_out_acc(z_ * 0.5f, vf15, acc);          \
        quat_of(a_, b_, c_, pair);                                 \
    })

/* The rows of the matrix of a quaternion. */
static __inline__ void matrix_from_quat(vu0_q *m, vu0_q q) {
    s32 acc;

    vu0_quat_rows_held(m, q, acc);
}

/* A vector from its two halves. */
static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

/* Per-frame update of the overlay menu: counts down its timers and acts on the current state. State 6 is a camera that
 * draws back from the focus, circles it with the stick, turns home and then blends into the saved view. */
void func_0045A7F0(void) {
    f32 distance;
    vu0_q offset;
    vu0_q sub;
    vu0_q pos;
    vu0_q dir;
    f32 volume;
    s32 i;
    s32 mode;
    Type4 *moby;

    func_004E0858();
    D_00221324 = D_00239660.f94;
    if (D_00239660.f44 != 0) {
        D_00239660.f44--;
    }
    if (D_00239660.hide != 0) {
        D_00239660.hide--;
    }
    switch (D_00239660.state) {
    case 2:
        if ((u32)(D_00171948.f1C4 - 0xF) >= 2 && D_00171948.f1CC != 0xF && func_0049F010(4) != 0) {
            volume = 0.35f;
            if (D_00171DF5[0] == 4) {
                volume = 0.4f;
            }
            func_0049E790(4, func_0045E038(0x3464), func_0045C610, 2, volume, 0, 0, 1);
        }
        func_00505AD8(4);
        func_004968E8();
        func_00496928(4);
        break;
    case 4:
        D_00239660.frames++;
        if (D_00239660.frames >= 0x1F && D_00239660.delay != 0) {
            D_00239660.delay--;
        }
        if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
            D_00171B2C[0] = 0;
            func_004E5550();
        }
        break;
    case 3:
        switch (D_00239660.step) {
        case 0:
            if (D_00239660.f44 == 0) {
                D_00239660.step = 1;
            }
            break;
        case 1:
            if (D_0021DDCC->f1A4 & 0x10) {
                func_0047F768(0, 0);
            } else if (D_0021DDCC->f1A4 & 0x40) {
                func_004494E8(4, 0);
                D_00239660.step = 2;
                D_00239660.frames = 0x258;
                D_00221520 = 0;
            }
            break;
        case 2:
            if (D_00239660.frames == 0 || --D_00239660.frames == 0) {
                D_00221520 = 1;
                D_00239660.step = 3;
            } else if (D_0021DDCC->f1A4 & 0x10) {
                func_004494E8(4, 0);
                D_00221520 = 1;
                func_0047F768(0, 0);
            } else if (D_0021DDCC->f1A4 & 0x40) {
                D_00221520 = 0;
                func_0047F768(0, 0);
            }
            break;
        case 3:
            if (D_0021DDCC->f1A4 & 0x40) {
                func_0047F768(0, 0);
            }
            break;
        default:
            func_0047F768(0, 0);
            break;
        }
        break;
    case 1:
        D_00239660.frames++;
        if (D_00239660.frames >= 0x1F && D_00239660.delay != 0) {
            D_00239660.delay--;
        }
        switch (func_00465C08()) {
        case 3:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                D_00239660.result = 2;
                func_0047F768(0, 0);
            }
            break;
        case 8:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x20)) {
                func_00465F10(1);
                D_00239660.result = 2;
            } else if (D_00239660.f44 == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                if (D_0021EE19 == 0) {
                    func_00465F10(2);
                    if (func_00496308() == 0) {
                        func_00465DF8(1);
                    }
                    func_00465DF8(3);
                    D_00239660.result = 1;
                    if (D_0021EE18 == 0) {
                        if (D_0021EDD4 == 1) {
                            func_0047F768(6, 0);
                        } else {
                            func_0047F768(0, 0);
                        }
                    }
                } else {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            }
            break;
        case 15:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x20)) {
                func_00465F10(1);
                D_00239660.result = 2;
            } else if (D_00239660.f44 == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                if (D_0021EE19 == 0) {
                    func_00465F10(2);
                    func_00465DF8(0);
                    D_00239660.result = 1;
                    if (D_0021EE18 == 0) {
                        func_0047F768(0, 0);
                    }
                } else {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            }
            break;
        case 31:
            if (D_0021DDCC->f1A4 & 0x20) {
                func_00465F10(1);
            } else if (D_0021DDCC->f1A4 & 0x10) {
                func_00465F10(2);
                func_00465DF8(0);
            }
            break;
        case 22:
            if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                func_00465DF8(0);
                func_00465F10(3);
                D_00239660.result = 2;
                {
                    u8 online = D_0021EE18;
                    if (online != 0) {
                        func_0047F768(0, 0);
                    } else {
                        func_0047F768(online, 0);
                    }
                }
            }
            break;
        case 19:
        case 20:
        case 24:
            if (D_00239660.f68 > 0) {
                if (--D_00239660.f68 <= 0) {
                    if (D_00171948.f8 == 2) {
                        {
                            s32 v = D_00171948.f10;
                            if (v == 0) {
                                func_00464AF8(0xB);
                            } else if (v == -1) {
                                D_00171948.f10 = 0;
                                func_00464AF8(0xB);
                            } else if (v == -2) {
                                func_00464AF8(7);
                            } else {
                                func_00464AF8(0xE);
                            }
                        }
                        func_0047F768(0, 0);
                    } else {
                        D_00239660.result = 2;
                        func_004E5550();
                    }
                }
            } else if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                if (D_0021EE19 != 0) {
                    D_00239660.f68 = 0xF;
                } else {
                    func_00465DF8(0);
                    func_00465F10(3);
                    D_00239660.result = 2;
                    func_0047F768(0, 0);
                }
            }
            break;
        case 1:
        case 18:
            if (func_00465E80(1) == 0 && func_00465E80(3) == 0) {
                func_0047F768(0, 0);
            }
            break;
        case 14:
            if (D_0021EDD4 == 1) {
                if (D_0021FB95 == 0) {
                    func_0047F768(0, 0);
                }
            } else if (D_002213E0 == 0) {
                break;
            }
        case 4:
        case 5:
        case 7:
            if (D_00239660.delay == 0) {
                s32 buttons = D_0021DDCC->f1A4;
                if (D_0021EDD4 == 0 ? buttons & 0x10 : buttons & 0x40) {
                    func_00465DF8(0);
                    D_00239660.result = 1;
                    func_0047F768(0, 0);
                }
            }
            break;
        case 21:
            if (D_0021EE18 != 0 && D_002213E0 == 0) {
                if (D_00239660.delay == 0) {
                    s32 pad = D_0021DDCC->f1A4;
                    if (pad & 0x40) {
                        func_004661D8();
                        func_00465DF8(0);
                        D_00239660.result = 2;
                        func_004E5550();
                    } else if (D_0021EDD4 == 0 && (pad & 0x10)) {
                        func_00465DF8(0);
                        D_00239660.result = 1;
                        func_0047F768(0, 0);
                    }
                }
            } else if (D_0021EE19 != 0) {
                if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x40)) {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            } else if (D_00239660.delay == 0) {
                s32 buttons = D_0021DDCC->f1A4;
                mode = D_0021EDD4;
                if (mode == 0 ? buttons & 0x10 : buttons & 0x40) {
                    if (mode == 1) {
                        func_00465DF8(0);
                        D_00239660.result = 2;
                        func_0047F768(0, 0);
                    } else {
                        func_00465DF8(0);
                        D_00239660.result = 1;
                        func_0047F768(0, 0);
                    }
                }
            }
            break;
        case 26:
        case 27:
            if (D_00239660.delay == 0) {
                s32 pad = D_0021DDCC->f1A4;
                if (pad & 0x40) {
                    func_004661D8();
                    func_00465DF8(0);
                    func_00465F10(3);
                    D_00239660.result = 2;
                    func_004E5550();
                } else if (pad & 0x10) {
                    func_00465F10(3);
                    D_00239660.result = 1;
                    func_0047F768(0, 0);
                }
            }
            break;
        case 6:
            if (D_0021EE18 != 0) {
                if (D_002213E0 == 0) {
                    if (D_00239660.delay == 0) {
                        if (D_0021DDCC->f1A4 & 0x40) {
                            func_004661D8();
                            D_00239660.result = 2;
                            func_00465DF8(0);
                            func_004E5550();
                        }
                        if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                            func_00465DF8(0);
                            D_00239660.result = 1;
                            func_0047F768(0, 0);
                        }
                    }
                } else if (D_00239660.delay == 0) {
                    s32 buttons = D_0021DDCC->f1A4;
                    if (D_0021EDD4 == 1 ? buttons & 0x10 : buttons & 0x40) {
                        func_00465DF8(0);
                        D_00239660.result = 1;
                        func_0047F768(0, 0);
                    }
                }
            } else if (D_0021EE19 != 0) {
                if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x20)) {
                    D_00239660.result = 2;
                    func_004E5550();
                }
            } else {
                mode = D_0021EDD4;
                if (D_00239660.delay == 0 && (D_0021DDCC->f1A4 & (mode == 0 ? 0x10 : 0x20))) {
                    func_00465DF8(0);
                    D_00239660.result = 1;
                    func_0047F768(0, 0);
                } else if (mode == 1 && D_00239660.delay == 0 && (D_0021DDCC->f1A4 & 0x10)) {
                    func_00465DF8(0);
                    D_00239660.result = mode;
                    func_0047F768(0, 0);
                    D_0021DE80 = 7;
                }
            }
            break;
        case 11:
            if (func_00465E80(1) == 0 && func_00465E80(3) == 0) {
                func_0047F768(0, 0);
            }
            break;
        }
        break;
    case 6:
        switch (D_00239660.step) {
        case 0:
            *(CamPair *)&D_00239660 = *(CamPair *)&D_00229BC0;
            D_00239660.step = 1;
            if (D_0021DE10 == 0xB) {
                if (vu0_lane_x(*(vu0_q *)D_002212C0) == 200.0f) {
                    D_0021ED34 = 0xAF;
                } else {
                    D_0021ED34 = 0x7D;
                }
            }
            break;
        case 1: {
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            sub = D_00229BC0.a;
            sub = vu0_sub_xyz(sub, *(vu0_q *)D_002212C0);
            vu0_store_x_star(&distance, length_of(sub));
            func_00475AD0(&distance, &D_00239660.f6C, (f32)D_0021ED34, 0.041666668f, 0.041666668f, 5.0000005f);
            pos = vu0_resize_own(sub, distance);
            pos = vu0_add_xyz(pos, *(vu0_q *)D_002212C0);
            D_00229BC0.a = pos;
            func_0045BFA0((f32 *)&D_00239660.f70, 0);
            if ((f32)D_0021ED34 <= distance) {
                D_00239660.step = 2;
            }
            break;
        }
        case 2:
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            if (D_0021DDCC->f148 != 0.0f || D_0021DDCC->f14C != 0.0f) {
                offset = pack(vu0_zero_and_y(D_0021DDCC->f148), vu0_load_pair(D_0021DDCC->f14C, 0.0f));
                offset = vu0_turn(offset, D_00229BC0.m);
                to_length(&offset, 1.0f);
                scale_by(&offset, vu0_float_x((f32)-D_0021ED34 * (D_0021ED38 * 0.0174532924f * 0.016666668f)));
                func_0045C4C8(&offset);
            }
            func_0045BFA0((f32 *)&D_00239660.f70, 1);
            func_0045C3A0((f32 *)D_0021DDCC->f100);
            break;
        case 3: {
            Mat basis;
            f32 turn_step;
            f32 a;
            f32 length;
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            a = (f32)D_0021ED34;
            turn_step = a * (D_0021ED38 * 0.0174532924f * 0.016666668f);
            sub = D_00239660.q0;
            sub = vu0_sub_xyz(sub, *(vu0_q *)D_002212C0);
            pos = vu0_resize_own(sub, a);
            pos = vu0_add_xyz(pos, *(vu0_q *)D_002212C0);
            pos = vu0_sub_xyz(pos, D_00229BC0.a);
            dir = pos;
            transpose(&basis, D_00229BC0.m);
            dir = vu0_turn(pos, basis.r);
            dir = vu0_set_x(dir, vu0_const_x(0));
            if (is_zero_yz(dir)) {
                dir = vu0_set_y(dir, vu0_const_x(0x3F800000));
            }
            dir = vu0_from_quad(func_004FE080(dir, turn_step));
            dir = vu0_turn(dir, D_00229BC0.m);
            func_0045C4C8(&dir);
            func_0045BFA0((f32 *)&D_00239660.f70, 1);
            length = vu0_read_x(length_of(dir));
            if (below(length, turn_step - 0.01f)) {
                vu0_q *start;
                D_00221328 = 2;
                start = &D_00239660.q20;
                *start = D_00229BC0.a;
                func_00476D60(D_00229BC0.m, &D_00239660.q30);
                D_00239660.step = 4;
            }
            break;
        }
        case 4:
            if (D_0021DE10 != 0xB) {
                D_00221324 = 3;
            }
            func_00475AD0(&D_00239660.f6C, (f32 *)&D_00239660.f70, 1.0f, 0.00055555557f, 0.00055555557f, 0.025000002f);
            {
                s32 acc, vf15;
                f32 pair[2];

                D_00229BC0.a = vu0_lerp_acc(D_00239660.q20, D_00239660.q0, vu0_float_x(D_00239660.f6C), acc);
                matrix_from_quat(D_00229BC0.m, func_004FE228(euler_quat((f32 *)&D_00239660.q30), euler_quat((f32 *)&D_00239660.q10), D_00239660.f6C));
            }
            if (1.0f <= D_00239660.f6C) {
                func_0047F768(0, 0);
            }
            break;
        }
        D_00239660.f7E = 1;
        if (D_0021DDCC->f1A4 & 0x500) {
            if (D_00239660.step == 2) {
                D_00239660.f70 = 0;
                D_00239660.f6C = 0;
                D_00239660.step = 3;
            }
        }
        if ((u32)(D_0021DE10 - 0x16) < 2) {
            for (moby = D_002213F4; moby < D_0022140C; moby++) {
                if (moby->fBC == 0xD3D && moby->fA8 != 0) {
                    moby->fA8(moby);
                }
            }
        }
        break;
    case 7:
        if (D_00239660.step != 2) {
            if (D_00239660.step < 3) {
                if (D_00239660.step >= 0) {
                    D_00239660.step++;
                }
            }
        } else {
            func_0047F568(3, 2, D_00239660.f54, 0, 0);
            func_0047F548(3);
            D_00239660.step++;
        }
        break;
    case 8:
        switch (D_00239660.step) {
        case 0:
            func_0045C580();
            D_00239660.step++;
            break;
        case 1:
            if (D_0021DDCC->f1C4 & D_00239660.f8C) {
                D_00239660.result = 2;
                func_0047F768(0, 0);
            } else if (D_0021DDCC->f1C4 & D_00239660.f90) {
                D_00239660.result = 1;
                func_0047F768(0, 0);
            }
            break;
        }
        break;
    case 9:
        switch (D_00239660.step) {
        case 0:
            func_0045C580();
            D_00239660.step++;
            break;
        case 1:
            if (D_0021DDCC->f1C4 & D_00239660.f8C) {
                D_00239660.result = 2;
                func_004E21D8(0x12, 0, 0);
                func_0047F768(0, 0);
            }
            break;
        }
        break;
    case 10:
        switch (D_00239660.step) {
        case 0:
            func_0045C580();
            D_00239660.step++;
            if (D_0021DE6C != 0) {
                D_0021DE6C = D_0021DE6C == 0;
                func_004598E8();
                func_0047F768(D_00239660.f54, 0);
            }
            break;
        case 1:
            if (D_0021DDCC->f1C4 & 0x40) {
                D_00239660.result = 2;
                D_00239660.step++;
            } else if (D_0021DDCC->f1C0 & 0x10) {
                D_00239660.result = 1;
                func_0047F768(D_00239660.f54, 0);
            }
            break;
        case 2:
            D_00239660.frames = 0x384;
            D_00239660.step++;
            D_00239660.delay = 0;
            D_00239660.result = 0;
            D_0021DE6C = D_0021DE6C == 0;
            func_004598E8();
            break;
        case 3:
            if (D_0021DDCC->f1C4 & 0x20) {
                D_00239660.result = 2;
            } else if (D_0021DDCC->f1C4 & 0x10) {
                D_00239660.result = 1;
            }
            if (--D_00239660.frames > 0) {
                if (D_00239660.result == 0) {
                    break;
                }
            }
            D_00239660.step++;
            break;
        case 4:
            if (D_00239660.result >= 0) {
                if (D_00239660.result < 2) {
                    D_0021DE6C = D_0021DE6C == 0;
                    func_004598E8();
                }
            }
            D_00239660.step++;
            break;
        case 5:
            func_0047F768(D_00239660.f54, 0);
            break;
        }
        break;
    case 13:
        D_00239660.f7E = 1;
        func_0045D168();
        for (i = 0; i < D_0021DDA4[0]; i++) {
            func_00496928(i);
        }
        func_00496928(4);
        break;
    case 15:
        if (D_0021EDD4 != 0 || D_0021EDD8 != 0) {
            break;
        }
        func_0053C8F8(D_0021EDB8);
    case 11:
        func_0043D4C0();
        break;
    case 16:
        for (i = 0; i < D_0021DDA4[0]; i++) {
            func_00496928(i);
        }
        func_00496928(4);
        if (D_00239660.f98 == 0x582 && D_0021DD2C != 0) {
            func_0045C630(0x582);
        }
        break;
    }
}

/* The quaternion of a turn about a unit axis, given the sine of half the angle. */
static __inline__ vu0_q quat_of_sine(vu0_q unit, f32 sine) {
    vu0_q quat = unit;
    vu0_q axis = quat;
    vu0_q r, sum;
    s32 acc;

    sum = vu0_sum4_acc(vu0_mul(quat, quat), vu0_ones(), acc);
    quat = vu0_w_float(sqrt_asm(1.0f - sine * sine));
    r = vu0_resize4_sum(axis, sine, sum);
    return vu0_set_w(r, vu0_w_float(vec_w_r(quat)));
}

/* Turns the shared matrix about its first row by the stick's share of the turn rate. */
void func_0045C3A0(f32 *stick) {
    vu0_q rows[3];
    vu0_q x, y, z, q;
    s32 state, acc;
    f32 angle = *stick * (D_0021ED3C * 0.017453292f * 0.016666668f);

    q = quat_of_sine(D_00229BE0[0], angle);
    x = D_00229BE0[0];
    y = D_00229BE0[1];
    z = D_00229BE0[2];
    vu0_quat_rows(rows, q, state, acc);
    D_00229BE0[0] = vu0_quat_turn_row(x, state, acc);
    D_00229BE0[1] = vu0_quat_turn_row(y, state, acc);
    D_00229BE0[2] = vu0_quat_turn_row(z, state, acc);
}

/* Moves the camera by a step and puts it back at its set distance from the centre. */
void func_0045C4C8(vu0_q *step) {
    vu0_q *place = &D_00229BC0.a;

    *place = vu0_sub_xyz(*place, *(vu0_q *)D_002212C0);
    *place = vu0_add_xyz(*place, *step);
    *place = vu0_resize_at(place, D_0021ED34);
    D_00229BC0.a = vu0_add_xyz(D_00229BC0.a, *(vu0_q *)D_002212C0);
}
