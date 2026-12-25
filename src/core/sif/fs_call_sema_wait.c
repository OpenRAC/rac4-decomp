#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

// Runs a helper, passes `fs_call_sema` to another, then reports success.
extern s32 fs_call_sema[];

void fs_call_sema_init(void);
void func_00126BE0(s32 arg0);

/* Takes the file RPC call semaphore, creating it on first use, and returns 0. */
s32 fs_call_sema_wait(void) {
	fs_call_sema_init();
	func_00126BE0(fs_call_sema[0]);
	return 0;
}
