#include "common.h"
#include "names/level_00.h"

extern u8 mp_spinner_vtable[];
s32 func_L00_00710750();
void func_L00_00714400();

/* Constructs a base widget, switches it to the spinner vtable and initializes it; returns the
   spinner. */
s64 func_L00_00714388(char *spinner, s32 desc) {
    func_L00_00710750(spinner);
    *(s32 *)(spinner + 88) = (s32)mp_spinner_vtable;
    func_L00_00714400(spinner, desc);
    return (s32)spinner;
}
