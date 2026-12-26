/* cflags: -O2 -G8 */
#include "dreadzone_station_target.h"
#include "names/game.h"
#include "names/levels.h"

extern int station_target_init(void *);
extern int station_target_handle_damage(void *);
extern void func_005A85F8(void *, int, int);
extern void moby_set_state(void *, int, int);
extern void sound_play_moby(int, int, void *);
extern void moby_set_tint(void *, int, int, int);
extern void station_target_pulse_color_by_damage(void *);

/* Per-frame update of a destructible target: in state 2 moves to state 3 once destroyed, and on
   first entering state 3 plays a sound and tints the moby. */
void station_target_update(unsigned char *moby)
{
    int first_time;
    if (station_target_init(moby)) return;
    if (station_target_handle_damage(moby)) return;
    switch (moby[0x20]) {
    case 2: {
        func_005A85F8(moby, 17, -1);
        if (station_target_is_destroyed((DreadzoneTarget *)moby)) moby_set_state(moby, 3, -1);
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
    station_target_pulse_color_by_damage(moby);
}
