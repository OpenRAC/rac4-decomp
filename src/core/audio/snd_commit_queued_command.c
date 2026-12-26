#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Increments the counter that a gp-relative pointer table selects, then calls `snd_dispatch_callbacks`. */
extern s32 snd_dispatch_callbacks(void);
s32 *snd_command_buffers[2] = { 0, 0 };
s32 snd_command_buffer_index = 0;

/* Adds one to the entry count of the current command buffer and then calls `snd_dispatch_callbacks`,
   probably to send it. */
void snd_commit_queued_command(void)
{
	s32 *count;

	count = snd_command_buffers[snd_command_buffer_index];
	*count += 1;
	snd_dispatch_callbacks();
}
