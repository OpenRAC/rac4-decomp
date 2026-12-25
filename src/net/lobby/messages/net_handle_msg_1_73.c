#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef void (*net_callback_t)(s32, s32);

extern net_callback_t net_msg_1_73_callback[];
extern s32 net_msg_1_73_context[];

/* Handler for message 0x73 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Calls the network callback registered in `net_msg_1_73_callback` (if any) with the fourth argument and `net_msg_1_73_context`, then returns 28. */
s32 net_handle_msg_1_73(s32 arg0, s32 arg1, s32 arg2, s32 message) {
	net_callback_t fp = net_msg_1_73_callback[0];

	if (fp != 0) {
		fp(message, net_msg_1_73_context[0]);
	}

	return 0x1C;
}
