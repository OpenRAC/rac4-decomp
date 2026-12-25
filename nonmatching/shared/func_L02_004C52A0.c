/* Not matching yet: BYTES 27/1368 (9 words differ) (tools/try_func.py func_L02_004C52A0 --diff). Not part of the build. */
/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x100];
    f32 stick[4];
    u8 pad110[0x90];
    union {
        u32 buttons;
        u8 low;
    } u;
} Pad4C52A0;

typedef struct {
    u8 pad0[0x3BA];
    s16 f3BA;
    u8 pad3BC[0x2F00 - 0x3BC];
    Pad4C52A0 *f2F00;
    u8 pad2F04[0xC];
    s32 f2F10;
} Player4C52A0;

typedef struct {
    u8 pad0[0x2B8];
    Player4C52A0 *f2B8;
} Body4C52A0;

typedef struct {
    u8 pad0[0x170];
    Body4C52A0 *f170;
    u8 pad174[0x54];
    f32 f1C8;
    u8 pad1CC[2];
    u8 f1CE;
    u8 pad1CF[0x21];
    f32 f1F0;
    f32 f1F4;
    u8 pad1F8[0x15];
    u8 f20D;
    u8 pad20E[0xA];
    f32 f218;
    f32 f21C;
} Vehicle4C52A0;

typedef struct {
    u8 pad0[0xA8];
    u8 invert[4];
} Options4C52A0;

typedef struct {
    u8 pad0[0x30];
    f32 stick[4];
    f32 turn;
    f32 pitch;
} Input4C52A0;

extern Input4C52A0 D_0039AE70;
extern Options4C52A0 D_00171D38;
extern s32 D_00171E78[][10];
extern s32 func_L02_004C57F8(void *, Vehicle4C52A0 *);
static __inline__ f32 min_of(f32 a, f32 b) { return a > b ? b : a; }
static __inline__ f32 max_of(f32 a, f32 b) { return a < b ? b : a; }
extern f32 func_004756D0(f32, f32, f32);
static __inline__ f32 boosted(f32 a, f32 b, f32 k) { return min_of(a * b * k, 5.0f); }
static __inline__ f32 mix(f32 a, f32 b, f32 t) { return func_004756D0(a, b, t); }
extern f32 func_004757A0(f32 *, f32, f32);
extern s32 func_00453568(void *);
extern void func_00476158(void *, f32, f32, f32, f32);

static __inline__ u32 held(const Pad4C52A0 *pad, u32 mask) {
    return pad->u.buttons & mask;
}

static __inline__ f32 ratio(f32 part, f32 whole) { return part / whole; }
static __inline__ s32 is_more(f32 a, f32 b) { return a > b; }
static __inline__ f32 scaled(f32 a, f32 b) { return a * b; }
// Reads a vehicle's sticks and buttons from its driver's pad into the shared input block and returns the buttons it uses.
s32 func_L02_004C52A0(void *arg0, Vehicle4C52A0 *vehicle) {
    Player4C52A0 *player = vehicle->f170->f2B8;
    Pad4C52A0 *pad;
    s32 i;
    s32 major;
    s32 minor;
    f32 x;
    f32 y;
    f32 tilt;
    f32 length;
    f32 scale;
    f32 turn;
    f32 brake;
    f32 blend;
    f32 speed;
    f32 rate;
    f32 limit;
    f32 step;
    s32 mode;

    if (!player || player->f3BA) {
        return func_L02_004C57F8(arg0, vehicle);
    }
    pad = player->f2F00;
    for (i = 0; i < 2; i++) {
        x = pad->stick[i * 2];
        y = pad->stick[i * 2 + 1];
        length = sqrt_asm(x * x + y * y);
        if (length < 0.01f) {
            D_0039AE70.stick[i * 2] = x;
            D_0039AE70.stick[i * 2 + 1] = pad->stick[i * 2 + 1];
        } else {
            if (fabs_asm(x) > fabs_asm(y)) {
                major = i * 2;
                minor = i * 2 + 1;
            } else {
                minor = i * 2;
                major = i * 2 + 1;
            }
            scale = length / fabsf(pad->stick[major]);
            if (0.0f < pad->stick[major]) {
                D_0039AE70.stick[major] = length;
            } else {
                D_0039AE70.stick[major] = -length;
            }
            D_0039AE70.stick[major] = max_of(min_of(D_0039AE70.stick[major], 1.0f), -1.0f);
            D_0039AE70.stick[minor] = max_of(min_of(pad->stick[minor] * scale, 1.0f), -1.0f);
        }
    }
    turn = -D_0039AE70.stick[0];
    turn = min_of(turn, 1.0f);
    turn = max_of(turn, -1.0f);
    mode = D_00171D38.invert[player->f2F10];
    if (mode && D_00171E78[mode][player->f2F10]) {
        turn = -turn;
    }
    D_0039AE70.turn = turn;
    vehicle->f1F0 = turn;
    brake = 0.0f;
    if ((held(pad, 1) && !held(pad, 2) && 0.0f < turn) || (held(pad, 2) && ((pad->u.low ^ 1) & 1) && turn < 0.0f)) {
        brake = 1.0f;
    } else if ((D_0039AE70.stick[2] < 0.0f && 0.0f < turn) || (0.0f < D_0039AE70.stick[2] && turn < 0.0f)) {
        brake = fabsf(D_0039AE70.stick[2]);
    }
    func_004757A0(&vehicle->f218, func_004756D0(1.0f, 1.5f, brake), 0.016666668f);
    brake = 0.0f;
    if (0.0f < D_0039AE70.stick[3]) {
        brake = D_0039AE70.stick[3];
    }
    func_004757A0(&vehicle->f21C, func_004756D0(1.0f, 2.0f, brake), 0.016666668f);
    if (0.99f < fabs_asm(turn)) {
        s32 count = vehicle->f20D + 1;

        if (count > 30) {
            count = 30;
        }
        vehicle->f20D = count;
    } else {
        func_00453568(&vehicle->f20D);
    }
    blend = 1.0f;
    if (vehicle->f20D) {
        blend = func_004756D0(1.0f, 1.5f, ratio(vehicle->f20D, 30.0f));
    }
    speed = min_of(vehicle->f218 * vehicle->f21C * blend, 5.0f);
    rate = scaled(turn, 0.14544411f) * speed;
    limit = func_004756D0(1.0f, speed, 0.25f) * 0.0014544411f;
    step = func_004756D0(1.0f, speed, 0.25f) * 0.0014544411f;
    if (rate == 0.0f && fabsf(vehicle->f1C8) < step) {
        vehicle->f1C8 = 0.0f;
    } else {
        func_00476158(&vehicle->f1C8, rate, limit, step, 0.14544411f);
    }
    if (vehicle->f1CE) {
        D_0039AE70.pitch = 0.0f;
        vehicle->f1F4 = 0.0f;
        return pad->u.buttons & 0x28;
    }
    if ((pad->u.buttons & 3) == 1) {
        D_0039AE70.pitch = -1.0f;
    } else if ((pad->u.buttons & 3) == 2) {
        D_0039AE70.pitch = 1.0f;
    } else {
        D_0039AE70.pitch = 0.0f;
    }
    D_0039AE70.pitch = max_of(min_of(D_0039AE70.pitch + D_0039AE70.stick[2], 1.0f), -1.0f);
    vehicle->f1F4 = D_0039AE70.stick[3];
    return pad->u.buttons & 0x6F;
}
