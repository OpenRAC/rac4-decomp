#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void camera_build_view_matrices(void);
extern void func_00448788(void);
extern void screen_busy_icon_and_fade_draw(void);
extern void func_00459758(void);

typedef void (*Type1)(s32);

Type1 D_00220940 = 0;
s32 loaded_vu1_program = 0;

/* Runs the two init routines, clears the status flag to -1, then invokes
   the optional callback in D_00220940 with the argument before teardown. */
void func_004F35B0(s32 arg0) {
    Type1 fp;

    camera_build_view_matrices();
    func_00448788();

    fp = D_00220940;
    loaded_vu1_program = -1;
    if (fp != 0) {
        fp(arg0);
    }

    screen_busy_icon_and_fade_draw();
    func_00459758();
}
