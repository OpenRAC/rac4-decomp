#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 headset_start_playback(s32);

s32 voice_headset_handle = 0;
s32 voice_playback_active = 0;

/* Dispatch a queued request once: 0 on success, 0x80000000 when idle or rejected */
s32 voice_playback_start(void) {
	if (voice_headset_handle == -1) {
		goto fail;
	}
	if (voice_playback_active != 1) {
		if (headset_start_playback(voice_headset_handle) == 0) {
			goto ok;
		}
		goto fail;
	}
	return 0;
fail:
	return 0x80000000;
ok:
	voice_playback_active = 1;
	return 0;
}
