#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef s32 (*net_callback_t)(s32, s32);

extern s32 net_reply_1_19_user_data[];
extern net_callback_t net_reply_1_19_callback[];

/* Hands the fourth argument to the registered network callback (if one is set) and returns the status code 0xC4. */
s32 net_handle_msg_1_1a(s32 param0, s32 param1, s32 param2, s32 param3) {
	net_callback_t callback = net_reply_1_19_callback[0];

	if (callback != 0) {
		callback(param3, net_reply_1_19_user_data[0]);
	}
	return 0xC4;
}
