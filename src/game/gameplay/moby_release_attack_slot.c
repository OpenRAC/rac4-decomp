#include "pal/object_data.h"
#include "names/game.h"

extern char *moby_get_damage_vars(void *);
/* If the moby's record is in state 2 with a target, sets the state to 1, removes the moby from
   the target's eight slots and subtracts the record's amount from the target's total. */
void moby_release_attack_slot(void *moby)
{
    char *record = (char *)(u32)moby_pvar_header_word0c(moby);
    if (record && *(void **)(record + 0x10) && *(short *)(record + 0x16) == 2) {
        char *target_record;
        int i;
        void **s;
        *(short *)(record + 0x16) = 1;
        target_record = moby_get_damage_vars(*(void **)(record + 0x10));
        if (target_record) {
            s = (void **)(target_record + 0x50);
            for (i = 7; i >= 0; i--, s++)
                if (*s == moby)
                    *s = 0;
            *(int *)(target_record + 0x4C) -= *(int *)(record + 0x40);
        }
    }
}
