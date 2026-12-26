#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
extern u64 screen_effect_setup_packet[];
extern int screen_effects_setup_packet_size;
/* Build the fixed command record and set its byte count. */
void screen_effects_build_setup_packet(void)
{
    screen_effect_setup_packet[0] = 0x1000000000000004ULL;
    screen_effect_setup_packet[1] = 14;
    screen_effect_setup_packet[2] = 0;
    screen_effect_setup_packet[3] = 63;
    screen_effect_setup_packet[4] = 0xA0000000A0ULL;
    screen_effect_setup_packet[5] = 25;
    screen_effect_setup_packet[6] = 96;
    screen_effect_setup_packet[7] = 21;
    screen_effect_setup_packet[8] = 5;
    screen_effect_setup_packet[9] = 9;
    screen_effects_setup_packet_size = 80;
}
