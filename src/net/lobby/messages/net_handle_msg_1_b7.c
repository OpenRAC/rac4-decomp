#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the optional net callback stored in `net_msg_1_b7_callback` with the fourth argument and `net_msg_1_b7_context`, then returns 0x1DC. */
extern void (*net_msg_1_b7_callback[])(s32, s32);
extern s32 net_msg_1_b7_context[];

/* Handler for message 0xB7 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 476 bytes. */
s32 net_handle_msg_1_b7(s32 arg0, s32 arg1, s32 arg2, s32 message) {
	void (*fp)(s32, s32) = net_msg_1_b7_callback[0];
	s32 cb = message;

	if (fp) {
		fp(cb, net_msg_1_b7_context[0]);
	}
	return 0x1DC;
}
