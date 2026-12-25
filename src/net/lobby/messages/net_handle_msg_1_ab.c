#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_ab_callback[])(s32, s32);
extern s32 net_msg_1_ab_context[];

/* Handler for message 0xAB of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 200 bytes. */
s32 net_handle_msg_1_ab(s32 arg0, s32 arg1, s32 arg2, s32 message) {
	void (*handler)(s32, s32) = net_msg_1_ab_callback[0];
	if (handler != 0) {
		handler(message, net_msg_1_ab_context[0]);
	}
	return 200;
}
