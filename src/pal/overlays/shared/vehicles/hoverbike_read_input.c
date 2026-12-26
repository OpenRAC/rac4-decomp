/* cflags: @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
    s32 player_index;
} Player4C52A0;

typedef struct {
    u8 pad0[0x2B8];
    Player4C52A0 *hero;
} Body4C52A0;

typedef struct {
    u8 pad0[0x170];
    Body4C52A0 *vehicle;
    u8 pad174[0x54];
    f32 turn_rate;
    u8 pad1CC[2];
    u8 no_jump;
    u8 pad1CF[0x21];
    f32 turn_input;
    f32 f1F4;
    u8 pad1F8[0x15];
    u8 full_turn_frames;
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
    f32 strafe;
} Input4C52A0;

extern Input4C52A0 hoverbike_work;
extern Options4C52A0 game_settings;
extern s32 camera_invert_yaw[][10];
extern s32 hoverbike_clear_input(void *, Vehicle4C52A0 *);

static __inline__ f32 min_of(f32 a, f32 b) { return a > b ? b : a; }
static __inline__ f32 max_of(f32 a, f32 b) { return a < b ? b : a; }

extern f32 lerp_float_pal(f32, f32, f32);
extern f32 func_00476080(f32 *, f32, f32);
extern s32 timer_tick_byte(void *);
extern void math_velocity_approach_accel(void *, f32, f32, f32, f32);

static __inline__ u32 held(const Pad4C52A0 *pad, u32 mask) {
    return pad->u.buttons & mask;
}

static __inline__ f32 ratio(f32 part, f32 whole) { return part / whole; }
static __inline__ f32 scaled(f32 a, f32 b) { return a * b; }
// Reads a vehicle's sticks and buttons from its driver's pad into the shared input block and returns the buttons it uses.
s32 hoverbike_read_input(void *moby, Vehicle4C52A0 *vars) {
    Player4C52A0 *hero = vars->vehicle->hero;
    Pad4C52A0 *pad;
    s32 i;
    s32 major;
    s32 minor;
    f32 x;
    f32 y;
    f32 tilt;
    f32 stick_length;
    f32 scale;
    f32 turn;
    f32 brake;
    f32 blend;
    f32 speed;
    f32 rate;
    f32 limit;
    f32 step;
    s32 invert_setting;

    if (!hero || hero->f3BA) {
        return hoverbike_clear_input(moby, vars);
    }
    pad = hero->f2F00;
    for (i = 0; i < 2; i++) {
        x = pad->stick[i * 2];
        y = pad->stick[i * 2 + 1];
        stick_length = sqrt_asm(x * x + y * y);
        if (stick_length < 0.01f) {
            hoverbike_work.stick[i * 2] = x;
            hoverbike_work.stick[i * 2 + 1] = pad->stick[i * 2 + 1];
        } else {
            if (fabs_asm(x) > fabs_asm(y)) {
                major = i * 2;
                minor = i * 2 + 1;
            } else {
                minor = i * 2;
                major = i * 2 + 1;
            }
            scale = stick_length / fabsf(pad->stick[major]);
            if (0.0f < pad->stick[major]) {
                hoverbike_work.stick[major] = stick_length;
            } else {
                hoverbike_work.stick[major] = -stick_length;
            }
            hoverbike_work.stick[major] = max_of(min_of(hoverbike_work.stick[major], 1.0f), -1.0f);
            hoverbike_work.stick[minor] = max_of(min_of(pad->stick[minor] * scale, 1.0f), -1.0f);
        }
    }
    turn = -hoverbike_work.stick[0];
    turn = min_of(turn, 1.0f);
    turn = max_of(turn, -1.0f);
    invert_setting = game_settings.invert[hero->player_index];
    if (invert_setting && camera_invert_yaw[invert_setting][hero->player_index]) {
        turn = -turn;
    }
    hoverbike_work.turn = turn;
    vars->turn_input = turn;
    brake = 0.0f;
    if ((held(pad, 1) && !held(pad, 2) && 0.0f < turn) || (held(pad, 2) && ((pad->u.low ^ 1) & 1) && turn < 0.0f)) {
        brake = 1.0f;
    } else if ((hoverbike_work.stick[2] < 0.0f && 0.0f < turn) || (0.0f < hoverbike_work.stick[2] && turn < 0.0f)) {
        brake = fabsf(hoverbike_work.stick[2]);
    }
    func_00476080(&vars->f218, lerp_float_pal(1.0f, 1.5f, brake), 0.020000001f);
    brake = 0.0f;
    if (0.0f < hoverbike_work.stick[3]) {
        brake = hoverbike_work.stick[3];
    }
    func_00476080(&vars->f21C, lerp_float_pal(1.0f, 2.0f, brake), 0.020000001f);
    if (0.99f < fabs_asm(turn)) {
        s32 count = vars->full_turn_frames + 1;

        if (count > 25) {
            count = 25;
        }
        vars->full_turn_frames = count;
    } else {
        timer_tick_byte(&vars->full_turn_frames);
    }
    blend = 1.0f;
    if (vars->full_turn_frames) {
        blend = lerp_float_pal(1.0f, 1.5f, ratio(vars->full_turn_frames, 25.0f));
        /* FAKEMATCH: writes nothing. global-alloc gives blend $f12 because it is copied there for the call; the disc has it in $f3
         * with a move to $f12. The clobber makes the two registers conflict; no plain form of the blend or the speed does. */
        __asm__("" : : : "$f12");
    }
    speed = min_of(vars->f218 * vars->f21C * blend, 5.0f);
    rate = scaled(turn, 0.17453294f) * speed;
    limit = lerp_float_pal(1.0f, speed, 0.25f) * 0.0020943952f;
    step = lerp_float_pal(1.0f, speed, 0.25f) * 0.0020943952f;
    if (rate == 0.0f && fabsf(vars->turn_rate) < step) {
        vars->turn_rate = 0.0f;
    } else {
        math_velocity_approach_accel(&vars->turn_rate, rate, limit, step, 0.17453294f);
    }
    if (vars->no_jump) {
        hoverbike_work.strafe = 0.0f;
        vars->f1F4 = 0.0f;
        return pad->u.buttons & 0x28;
    }
    if ((pad->u.buttons & 3) == 1) {
        hoverbike_work.strafe = -1.0f;
    } else if ((pad->u.buttons & 3) == 2) {
        hoverbike_work.strafe = 1.0f;
    } else {
        hoverbike_work.strafe = 0.0f;
    }
    hoverbike_work.strafe = max_of(min_of(hoverbike_work.strafe + hoverbike_work.stick[2], 1.0f), -1.0f);
    vars->f1F4 = hoverbike_work.stick[3];
    return pad->u.buttons & 0x6F;
}
