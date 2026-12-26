#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern void item_stand_is_empty(void *);
extern int item_stand_has_item(void *);

// Release the linked object's held resources, then clear its state word.
void item_stand_remove_model(void *object) {
    char *linked = *(char **)((char *)object + 0xAC);
    if (*(void **)(linked + 4) != 0) {
        if (item_stand_has_item(object) != 0) {
            if (*(short *)(*(char **)(linked + 4) + 0xBC) == 0x2106) {
                func_L00_005DD4A0(*(void **)(linked + 0x20));
                *(void **)(linked + 0x20) = 0;
            }
            func_L00_005DD4A0(*(void **)(linked + 4));
        } else {
            item_stand_is_empty(object);
        }
        *(void **)(linked + 4) = 0;
    }
    *(int *)(linked + 0x40) = 0;
}
