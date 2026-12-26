#include "common.h"
#include "names/levels.h"

extern void mp_widget_set_fitted_text(s32, s32, s32, s32, s32);

// Forward the four arguments to `mp_widget_set_fitted_text` with its fifth argument set to 1.
void mp_widget_set_fitted_text_primary(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    mp_widget_set_fitted_text(arg0, arg1, arg2, arg3, 1);
}
