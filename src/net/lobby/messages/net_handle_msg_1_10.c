#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_10_callback[];
extern s32 net_msg_1_10_context[];

/* Calls the optional callback stored in `net_msg_1_10_callback`[0] with the 4th argument and `net_msg_1_10_context`[0], then returns 28. */
s32 net_handle_msg_1_10(s32 arg0, s32 arg1, s32 arg2, s32 reply) {
	void (*callback)(s32, s32) = (void (*)(s32, s32))net_msg_1_10_callback[0];

	if (callback != 0) {
		callback(reply, net_msg_1_10_context[0]);
	}

	return 0x1C;
}
