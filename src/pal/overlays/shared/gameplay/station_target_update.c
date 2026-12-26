/* cflags: -O2 -G8 */
#include "dreadzone_station_target.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern int station_target_init(void *);
extern int station_target_handle_damage(void *);
extern void recent_weapons_try_add_level(void *, int, int);
extern void func_00474368(void *, int, int);
extern void sound_play_moby_pal(int, int, void *);
extern void moby_set_tint(void *, int, int, int);
extern void station_target_pulse_color_by_damage(void *);

/* Update the object according to its current state. */
void station_target_update(unsigned char *moby)
{
    int first_time;
    if (station_target_init(moby)) return;
    if (station_target_handle_damage(moby)) return;
    switch (moby[0x20]) {
    case 2: {
        recent_weapons_try_add_level(moby, 17, -1);
        if (station_target_is_destroyed((DreadzoneTarget *)moby)) func_00474368(moby, 3, -1);
    break; }
    case 3: {
        if ((moby[0xbe] ^ 1) & 1) {
            moby[0xbe] |= 1;
            first_time = 1;
        } else first_time = 0;
        if (first_time) {
            sound_play_moby_pal(0, 0, moby);
            moby_set_tint(moby, 4, 0, 0);
        }
    }
    }
    station_target_pulse_color_by_damage(moby);
}
