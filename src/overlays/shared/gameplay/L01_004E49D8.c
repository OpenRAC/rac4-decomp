/* cflags: -O2 -G8 */
#include "dreadzone_station_target.h"
#include "names/game.h"

extern int func_L01_004E4AB8(void *);
extern int func_L01_004E4B20(void *);
extern void func_005A85F8(void *, int, int);
extern void moby_set_state(void *, int, int);
extern void sound_play_moby(int, int, void *);
extern void moby_set_tint(void *, int, int, int);
extern void func_L01_004E4C38(void *);

/* Per-frame update of a destructible target: in state 2 moves to state 3 once destroyed, and on
   first entering state 3 plays a sound and tints the moby. */
void func_L01_004E49D8(unsigned char *moby)
{
    int first_time;
    if (func_L01_004E4AB8(moby)) return;
    if (func_L01_004E4B20(moby)) return;
    switch (moby[0x20]) {
    case 2: {
        func_005A85F8(moby, 17, -1);
        if (func_L01_004E4E50((DreadzoneTarget *)moby)) moby_set_state(moby, 3, -1);
    break; }
    case 3: {
        if ((moby[0xbe] ^ 1) & 1) {
            moby[0xbe] |= 1;
            first_time = 1;
        } else first_time = 0;
        if (first_time) {
            sound_play_moby(0, 0, moby);
            moby_set_tint(moby, 4, 0, 0);
        }
    }
    }
    func_L01_004E4C38(moby);
}
