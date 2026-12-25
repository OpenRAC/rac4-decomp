#include "common.h"
#include "names/level_00.h"

extern u8 mp_text_line_vtable[];
s32 func_L00_00710750();
void func_L00_00713318();

/* Constructs a base widget, switches it to the text line vtable and initializes it; returns the
   line. */
s64 func_L00_007132A0(char *line, s32 desc) {
    func_L00_00710750(line);
    *(s32 *)(line + 88) = (s32)mp_text_line_vtable;
    func_L00_00713318(line, desc);
    return (s32)line;
}
