#include "common.h"
#include "names/levels.h"

extern s8 D_0030F3B8[];
void func_00638110(void);

// Run func_00638110, then clear the byte at D_0030F3B8.
void team_scoreboard_redraw_level(void) {
    func_00638110();
    D_0030F3B8[0] = 0;
}
