/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void (*net_msg_1_a4_callback)(int, int);
extern int net_msg_1_a4_context;

/* Handler for message 0xA4 of class 1: passes the message and the stored context value to the
   application's callback, if one is set. Returns the message size, 28 bytes. */
/* Dispatches the requested net mode id to the registered mode-change callback, if any. */
int net_handle_msg_1_a4(int arg0, int arg1, int arg2, int message) {
	void (*fp)(int, int) = net_msg_1_a4_callback;
	if (fp != 0) {
		fp(message, net_msg_1_a4_context);
	}
	return 0x1C;
}
