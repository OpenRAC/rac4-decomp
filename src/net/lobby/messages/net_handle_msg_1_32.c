#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_reply_1_31_callback[];
extern s32 net_reply_1_31_user_data[];

/* Calls the net callback stored in `net_reply_1_31_callback` (if set) with the fourth argument and the value in `net_reply_1_31_user_data`, then returns 328. */
s32 net_handle_msg_1_32(s32 param1, s32 param2, s32 param3, s32 param4) {
	void (*fp)(s32, s32) = (void (*)(s32, s32))net_reply_1_31_callback[0];

	if (fp != 0) {
		fp(param4, net_reply_1_31_user_data[0]);
	}
	return 328;
}
