#include "common.h"
#include "names/levels.h"
typedef struct {
 int f0; char f4; char pad5[0xBB]; char create_pending; char padC1[0x23];
 char fE4; char padE5[7]; char fEC; char padED[7]; char fF4;
 char padF5[0x67]; char player_list_enabled, player_list_pending; char pad15E[2]; int player_request_time, player_results_time;
 char f168; char pad169[3]; int player_refresh_interval, player_front_index; char pad174[0x24];
 char list_enabled, list_pending; char pad19A[2]; int f19C, f1A0; char f1A4;
 char pad1A5[3]; int f1A8, f1AC;
} MpChannelState;
/* Initialize the object fields. */
MpChannelState *mp_channel_initialize(MpChannelState *p) {
 p->f0 = -1;
 p->f4 = 0; p->create_pending = 0; p->fE4 = 0; p->fEC = 0; p->fF4 = 0;
 p->player_list_enabled = 0; p->player_list_pending = 0; p->player_request_time = -1; p->player_results_time = -1;
 p->f168 = 0; p->player_refresh_interval = 10000; p->player_front_index = -1;
 p->list_enabled = 0; p->list_pending = 0; p->f19C = -1; p->f1A0 = -1; p->f1A4 = 0; p->f1AC = -1; p->f1A8 = 10000;
 return p;
}
