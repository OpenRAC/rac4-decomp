#include "common.h"
#include "names/game.h"

typedef void (*unk_00501548_fn)(void);

typedef struct {
	u32 f00[4];
	unk_00501548_fn on_pre_draw;
} GuiScreen;

/* Calls the screen's pre-draw callback (+0x10) if set. */
void gui_screen_run_pre_draw(GuiScreen *screen) {
	unk_00501548_fn fp = screen->on_pre_draw;

	if (fp != 0) {
		fp();
	}
}
