#include "common.h"
#include "names/resident_data.h"

void func_004CA818();                                  /* extern */
void func_004CA850();                                  /* extern */
void func_004D22E0();                                 /* extern */
extern s32 game_difficulty;

/* Calls func_004D22E0(0), then leaves the save screen when the value is -1; otherwise stores it
   in `game_difficulty` and calls func_004CA818. */
void func_004CB220(s32 arg0) {
    func_004D22E0(0);
    if (arg0 == -1) {
        func_004CA850();
        return;
    }
    game_difficulty = arg0;
    func_004CA818();
}
