#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 ui_menu_states_short[];
extern void ui_menu_switch_page(s32, s32);

s32 ui_menu_open_count = 0;

/* Releases the slot of entry arg0: if the 0x3C-strided entry is marked busy, drop the active count, call the release handler and clear the flag */
void ui_menu_close(s32 arg0) {
	s32 offset;
	u8 *ptr;

	offset = arg0 * 0x3C;
	ptr = ui_menu_states_short + offset;
	if (*ptr != 0) {
		ui_menu_open_count = ui_menu_open_count - 1;
		ui_menu_switch_page(arg0, 0);
		*ptr = 0;
	}
}
