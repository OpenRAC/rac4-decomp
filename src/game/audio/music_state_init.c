#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
typedef struct MusicState {
    char p[0x24];
    int f24;
    char q[0x14];
    short f3C;
    char r[2];
    unsigned char f40, f41, f42, f43;
    int channel0_handle;
    char s[6];
    short channel0_state;
    char t[0x1C];
    int channel1_handle;
    char u[6];
    short channel1_state;
    char v[0x44];
    int channel3_handle;
    char w[6];
    short channel3_state;
} MusicState;
extern MusicState music_state[];
extern int D_002214D0;
extern unsigned int mission_voice_stream;
extern void voice_streams_init(void *);
/* Reset the shared panel fields and initialize its entries. */
void music_state_init(void)
{
    MusicState *p = music_state;
    p->f3C = p->f24 = -1;
    p->f40 = 32;
    p->f42 = 0;
    p->f43 = 0;
    p->channel0_handle = 0;
    p->channel0_state = 0;
    p->channel1_handle = 0;
    p->channel1_state = 0;
    p->channel3_handle = 0;
    p->channel3_state = 0;
    p->f41 = 0;
    voice_streams_init(&D_002214D0);
    mission_voice_stream = 0xFFFFFFFFu;
}
