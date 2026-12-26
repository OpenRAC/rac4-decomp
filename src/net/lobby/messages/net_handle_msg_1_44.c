#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_44_callback[])(s32, s32);
extern s32 net_msg_1_44_context[];

// Calls the optional net callback stored in `net_msg_1_44_callback` with the fourth incoming argument and the global `net_msg_1_44_context`, then returns 64.
s32 net_handle_msg_1_44(s32 param0, s32 param1, s32 param2, s32 param3) {
	s32 arg = param3;
	if (net_msg_1_44_callback[0] != 0) {
		net_msg_1_44_callback[0](arg, net_msg_1_44_context[0]);
	}
	return 0x40;
}
