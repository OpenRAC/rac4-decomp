#include "common.h"
#include "names/levels.h"

// Call `mp_widget_set_fitted_text` with the same arguments and 0.

extern void mp_widget_set_fitted_text(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* Calls `mp_widget_set_fitted_text` with the same arguments and a flag of 0. */
void mp_widget_set_fitted_text_unflagged(s32 text, s32 preserve, s32 color, s32 widget) {
    mp_widget_set_fitted_text(text, preserve, color, widget, 0);
}
