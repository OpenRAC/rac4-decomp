#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Calls the optional handler stored in `net_msg_1_63_callback` (when non-NULL) with the fourth
   argument and the global value `net_msg_1_63_context`, then returns the protocol id 0x1C. */
extern void (*net_msg_1_63_callback[])(s32, s32);
extern s32 net_msg_1_63_context[];

/* Handler for message 0x63 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
s32 net_handle_msg_1_63(s32 arg0, s32 arg1, s32 arg2, s32 message) {
	void (*handler)(s32, s32);

	handler = net_msg_1_63_callback[0];
	if (handler != 0) {
		handler(message, net_msg_1_63_context[0]);
	}
	return 0x1C;
}
