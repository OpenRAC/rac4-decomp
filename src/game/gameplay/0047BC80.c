#include "pal/object_data.h"

extern char *func_00476690(void *);
/* If the moby's record is in state 2 with a target, sets the state to 1, removes the moby from
   the target's eight slots and subtracts the record's amount from the target's total. */
void func_0047BC80(void *moby)
{
    char *record = (char *)(u32)func_0047BBD8(moby);
    if (record && *(void **)(record + 0x10) && *(short *)(record + 0x16) == 2) {
        char *target_record;
        int i;
        void **s;
        *(short *)(record + 0x16) = 1;
        target_record = func_00476690(*(void **)(record + 0x10));
        if (target_record) {
            s = (void **)(target_record + 0x50);
            for (i = 7; i >= 0; i--, s++)
                if (*s == moby)
                    *s = 0;
            *(int *)(target_record + 0x4C) -= *(int *)(record + 0x40);
        }
    }
}
