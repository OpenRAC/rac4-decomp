#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
	f32 left;
	f32 top;
	f32 right;
	f32 bottom;
} GuiClipRect;

extern GuiClipRect gui_clip_rects[];

s32 gui_clip_depth = 0;

/* Writes the four float arguments into the entry `gui_clip_depth` of the global float4 array `gui_clip_rects`. */
void gui_clip_store_rect(f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
	GuiClipRect *p = &gui_clip_rects[gui_clip_depth];
	p->left = fparg0;
	p->top = fparg1;
	p->right = fparg2;
	p->bottom = fparg3;
}
