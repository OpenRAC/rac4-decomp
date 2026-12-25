#include "common.h"
#include "names/game.h"

extern s32 func_0053CA40(s32 *, s32);
extern void *func_0053C920(s32 *, s32, s32, s32);
extern void guber_event_write(void *, void *, s32);

/* Unless one already exists, creates a guber event of type 6 holding the two bytes. */
void func_005263E0(s32 *guber, s32 first_flag, s32 second_flag)
{
    u8 byte;
    void *event;
    if (!func_0053CA40(guber, 6)) {
        event = func_0053C920(guber, 6, 0, 0);
        byte = first_flag;
        guber_event_write(event, &byte, 1);
        byte = second_flag;
        guber_event_write(event, &byte, 1);
    }
}
