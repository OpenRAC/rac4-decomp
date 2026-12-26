#include "common.h"
#include "names/levels.h"

/* The first argument is unused; retail reads the following two from a1/a2. */
typedef struct CarrierVars CarrierVars;
typedef struct CarrierSettings CarrierSettings;
struct CarrierSettings {
    char _p0[0x78];
    f32 f78;
};
struct CarrierVars {
    char _p0[0x170];
    s32 body;
    CarrierSettings *settings;
    char _p178[0xC];
    s32 play_state;
};

s32 func_131850(f32);
s32 func_L00_0066D220(s32, s32, s32);


/* A nonzero third argument sets the play state at +0x184 to 2. Otherwise, from state 0 or 3 it
   sets 1 and passes the converted value at +0x78 of the linked entry to func_L00_0066D220 when
   it is above -1. */
void carrier_play_second_sound(s32 unused0, CarrierVars *pvars, s32 stop) {
    f32 value;
    s32 play_state;

    if (stop != 0) {
        pvars->play_state = 2;
        return;
    }
    play_state = pvars->play_state;
    if ((play_state == 0) || (play_state == 3)) {
        pvars->play_state = 1;
        value = pvars->settings->f78;
        if (value > -1.0f) {
            func_L00_0066D220(func_131850(value), 0, pvars->body);
        }
    }
}
