#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 (*net_msg_1_8d_callback[])(s32, s32);
extern s32 net_msg_1_8d_context[];

/* Handler for message 0x8D of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 100 bytes. */
/* Calls the registered net callback with (message, `net_msg_1_8d_context`[0]) when one is set, otherwise returns 100. */
s32 net_handle_msg_1_8d(s32 arg0, s32 arg1, s32 arg2, s32 message) {
	s32 (*cb)(s32, s32) = net_msg_1_8d_callback[0];

	if (cb) {
		cb(message, net_msg_1_8d_context[0]);
	}
	return 100;
}
