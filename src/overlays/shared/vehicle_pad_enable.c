#include "common.h"
#include "names/levels.h"

// Set bytes +4 and +5 of the linked object to one.
void vehicle_pad_enable(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    linked[4] = 1;
    linked[5] = 1;
}
