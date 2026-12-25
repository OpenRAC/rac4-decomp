#include "pal/menu_handoff.h"

extern void func_0049C158(s32 kind, s32 index, s32 source, s32 mode);
extern void func_0049C200(s32 kind, s32 index);
extern void func_0049C248(s32 kind, s32 index);
extern void func_0049C328(s32 kind, s32 index, s32 mode);

/* Shows help text `arg1` in the screen's frame slot, or clears it for -1; unchanged text is not
   set again. */
void func_L00_0071F8B0(void *object, u32 source)
{
    PalMenuHandoffChild *selection = object;
    if ((u32)selection->f250 < 4U) {
        s32 kind = 4;
        if (selection->fA9 != 1) {
            kind = 0;
        }
        if (selection->f238 == source) {
            if (source != 0xFFFFFFFFU) {
                return;
            }
        }
        selection->f238 = source;
        if (source == 0xFFFFFFFFU) {
            func_0049C248(kind, selection->f250);
        } else {
            func_0049C158(kind, selection->f250, selection->f240 | source, 0);
            func_0049C328(kind, selection->f250, 1);
            func_0049C200(kind, selection->f250);
        }
    }
}
