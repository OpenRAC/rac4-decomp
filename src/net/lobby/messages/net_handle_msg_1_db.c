#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_msg_1_db_callback[];
extern s32 net_msg_1_db_context[];

/* Handler for message 0xDB of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 476 bytes. */
/* Calls the registered net handler (if any) with the 4th argument and a global value, then returns 476. */
s32 net_handle_msg_1_db(s32 arg0, s32 arg1, s32 arg2, s32 message) {
	s32 handler = net_msg_1_db_callback[0];
	s32 value = message;

	if (handler != 0) {
		((void (*)(s32, s32))handler)(value, net_msg_1_db_context[0]);
	}
	return 476;
}
