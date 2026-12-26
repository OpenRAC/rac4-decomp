/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 net_player_report_requested;

/* Sets the byte at `net_player_report_requested`, which makes the next network update send its report immediately. */
void net_request_player_report(void) {
    net_player_report_requested = 1;
}
