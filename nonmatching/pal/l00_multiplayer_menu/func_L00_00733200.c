/* PAL SCES_532.85 near miss.
 * BYTES 12/308 (4 words differ). Only the final virtual call differs. The compiler changes the condition
 * register and places the conditional move in the jalr delay slot.
 * Publishes the selected value and updates two linked widgets after testing values translated from 0x29 and
 * 0x30. Retail uses v0 to test the menu byte at +0x74C and fills the jalr delay slot with a2 = 0. All four
 * direct relocation checks agree.
 * Run python3 tools/check_func.py --version pal func_L00_00733200
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00733200.c --diff.
 */
#include "common.h"

typedef struct Widget Widget;

typedef struct {
    u8 p0[0x20];
    void (*setMode)(Widget *, s32, s32);
    u8 p24[0x80];
    void (*setEnabled)(Widget *, s32);
    s32 (*getValue)(Widget *);
} WidgetMethods;

struct Widget {
    u8 p0[0x58];
    const WidgetMethods *methods;
};

typedef struct {
    u8 p0[0xC0];
    Widget *selector;
    u8 pc4[0xC];
    Widget *field;
    u8 pd4[0x6C];
    Widget *control;
    u8 p144[0x608];
    u8 enabled;
} Menu;

extern s16 func_L00_00764420(s32);
extern s32 func_L00_007694B8(s32);
extern void func_L00_00733338(void *, s32);

/* Publish the selected value and update the two dependent controls. */
void func_L00_00733200(Menu *menu)
{
    Widget *selector = menu->selector;
    s32 value;

    func_L00_00733338(menu, func_L00_00764420(selector->methods->getValue(selector)));
    selector = menu->selector;
    value = selector->methods->getValue(selector);

    if (value == func_L00_007694B8(0x29) ||
        (selector = menu->selector, value = selector->methods->getValue(selector),
         value == func_L00_007694B8(0x30))) {
        Widget *field = menu->field;
        Widget *control;

        field->methods->setEnabled(field, 0);
        field = menu->field;
        field->methods->setMode(field, 3, 0);
        control = menu->control;
        control->methods->setMode(control, 3, 0);
    } else {
        Widget *field = menu->field;
        Widget *control;

        field->methods->setMode(field, 0, 0);
        field = menu->field;
        field->methods->setEnabled(field, menu->enabled != 0);
        control = menu->control;
        control->methods->setMode(control, menu->enabled ? 0 : 3, 0);
    }
}

/* December 8 PAL follow-up.
 * BYTES 12/308 (4 words differ).
 * No new compilation. Equivalent conditionals and scheduling trials tied on the final virtual
 * call. Retail kills the mode flag before loading the target and clears the third argument in
 * the call delay slot. Reconcile the callback signature with the shared PAL widget types.
 */

/* Reproduce: python3 tools/check_func.py --version pal func_L00_00733200 nonmatching/pal/l00_multiplayer_menu/func_L00_00733200.c --diff */
