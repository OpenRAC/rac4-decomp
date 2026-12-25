#include "common.h"
#include "names/core.h"

/* Increments the counter that a gp-relative pointer table selects, then calls func_00157F98. */
extern s32 func_00157F98(void);
s32 *D_0021DCC8[2] = { 0, 0 };
s32 D_0021DCE8 = 0;

/* Adds one to the entry count of the current command buffer and then calls func_00157F98,
   probably to send it. */
void snd_commit_queued_command(void)
{
	s32 *count;

	count = D_0021DCC8[D_0021DCE8];
	*count += 1;
	func_00157F98();
}
