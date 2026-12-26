#include "common.h"
#include "names/levels.h"

extern void *moby_guber_event_new(void *, void *, void *, s32);
extern void func_00611808(void *, void *, s32);

// Fetch a 0xFA-typed handle for the object and push a 4-byte value into it.
void ammo_pad_send_use_event(void *object, s32 value) {
	void *handle = moby_guber_event_new(object, 0, 0, 250);

	if (handle != 0) {
		s32 local = value;
		func_00611808(handle, &local, 4);
	}
}
