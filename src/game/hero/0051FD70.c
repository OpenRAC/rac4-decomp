#include "common.h"
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} Type1;

/* Fills the first free one of the hero's two records at 0x2D20 with the three values and marks
   it used; does nothing when both are taken. */
void func_0051FD70(char *hero, s32 b, s32 c, s32 d)
{
    Type1 *record = (Type1 *)(hero + 0x2D20);
    s32 i = 0;
    do {
        i++;
        if (!record->f0) {
            record->f0 = 1;
            record->f6 = d;
            record->f4 = c;
            record->f2 = b;
            return;
        }
        record++;
    } while (i < 2);
}
