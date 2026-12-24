/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x60];
    u32 color;
    u8 pad64[0xC0 - 0x64];
    vu0_q rows[3];
} Moby;
typedef struct {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x1F8 - 0x78];
    Moby *ship;
} Arena;
typedef struct {
    vu0_q row[4];
} Matrix;

extern Arena D_0023F600;
s32 D_0021E344 = -1;
f32 D_0021E2C4 = 0;
extern s32 D_00222A9C;

extern void func_L00_005E0FE0(Matrix *, Moby *, s32);
extern f32 func_00453940(f32);
extern s32 func_00453C68(s32, s32, f32);
extern void *func_L00_00616600(vu0_q *, s32, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern void func_L01_0052DCF0(vu0_q, vu0_q *);
extern void func_004493E8(void *, void (*)(void *), void *);
extern void func_L01_0052DF68(void *);

static inline s32 frame_of(const Arena *arena)
{
    return arena->frame;
}

/* Once a frame: the four lamps of the ship, two and two in turn, the spray of its two engines while they burn, and its trail. */
void func_L01_0052F6D8(void)
{
    Arena *arena = &D_0023F600;
    vu0_q place[4];
    vu0_q found[4];
    vu0_q at;
    vu0_q *m;
    vu0_q *rows;
    Moby *moby;
    f32 phase;
    f32 glow;
    s32 frame;
    vu0_q zw;
    vu0_q row;

    if (arena->frame == D_0021E344) return;
    D_0021E344 = arena->frame;
    moby = arena->ship;
    moby->color = 0x80808080;
    m = place;
    func_L00_005E0FE0((Matrix *)found, moby, 0);
    *(Matrix *)place = *(Matrix *)found;
    phase = (f32)(arena->frame % 60) / 60.0f;
    glow = (func_00453940((phase - 0.5f) * 3.1415927f * 2.0f) + 1.0f) * 0.5f;
    phase += 0.5f;
    zw = vu0_pair_const_q(0x40266666, 0x3F800000);
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0x3F333333, 0x3F0CCCCD), zw), m);
    at = found[0];
    func_L00_00616600(&at, 0, func_00453C68(0x60202080, 0x80808080, glow), -1, 1, 105000.0f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0xC0066666, 0xBF0CCCCD), zw), m);
    at = found[0];
    func_L00_00616600(&at, 0, func_00453C68(0x60202080, 0x80808080, glow), -1, 1, 105000.0f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    if (phase > 1.0f) phase -= 1.0f;
    glow = (func_00453940((phase - 0.5f) * 3.1415927f * 2.0f) + 1.0f) * 0.5f;
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0x3F333333, 0xBF0CCCCD), zw), m);
    at = found[0];
    func_L00_00616600(&at, 0, func_00453C68(0x60202080, 0x80808080, glow), -1, 1, 105000.0f * 1.2f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0xC0066666, 0x3F0CCCCD), zw), m);
    at = found[0];
    func_L00_00616600(&at, 0, func_00453C68(0x60202080, 0x80808080, glow), -1, 1, 105000.0f * 1.2f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    frame = arena->frame;
    if ((frame >= 11 && frame <= 14) || (frame >= 26 && frame <= 31) || (frame >= 36 && frame <= 44) || frame >= 51) {
        rows = found;
        func_0046C978(moby, 4, &at);
        row = moby->rows[0]; /* FAKEMATCH: a stand-in for the row; set twice, it leaves local-alloc and global-alloc gives it $v1. */
        found[0] = row;
        found[1] = moby->rows[1];
        found[2] = moby->rows[2];
        func_L01_0052DCF0(at, rows);
        func_0046C978(moby, 5, &at);
        row = moby->rows[0]; /* FAKEMATCH: a stand-in for the row; set twice, it leaves local-alloc and global-alloc gives it $v1. */
        found[0] = row;
        found[1] = moby->rows[1];
        found[2] = moby->rows[2];
        func_L01_0052DCF0(at, rows);
    }
    if (frame_of(&D_0023F600) >= 11) {
        if (D_0023F600.frame >= 51) {
            D_0021E2C4 = 1.0f;
        } else {
            D_0021E2C4 = (f32)(D_0023F600.frame - 10) / 40.0f;
        }
        func_004493E8(&D_00222A9C, func_L01_0052DF68, moby);
    }
}
