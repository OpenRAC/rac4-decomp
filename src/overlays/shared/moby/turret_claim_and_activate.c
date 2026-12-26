#include "common.h"
#include "names/levels.h"

extern void func_00568B98(void *o, u8 state, s32 type);

/* If the turret is unoccupied and unclaimed or claimed by this hero, records the claim, sets
   state 2 and returns 1; otherwise returns 0. */
s32 turret_claim_and_activate(void *moby, s32 hero) {
	s32 *vars = *(s32 **)((u8 *)moby + 0xAC);

	if (vars[0x140 / 4] != 0) {
		return 0;
	}
	if (vars[0x144 / 4] == 0) {
		goto body;
	}
	if (vars[0x144 / 4] != hero) {
		return 0;
	}
body:
	vars[0x144 / 4] = hero;
	func_00568B98(moby, 2, -1);
	return 1;
}
