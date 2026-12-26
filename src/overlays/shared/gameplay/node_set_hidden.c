#include "common.h"
#include "names/levels.h"

extern s32 func_004CA7F8();
extern void capture_point_send_event7(s32 arg0, s32 arg1);

// If func_004CA7F8 returns zero, call `capture_point_send_event7` with the object and the low byte of the value, and store that byte at +0x2DD of the linked object.
void node_set_hidden(void *arg0, s32 arg1)
{
    u8 *linked = *(u8 **)((u8 *)arg0 + 0xAC);
    s32 value = arg1 & 0xFF;

    if (func_004CA7F8() == 0) {
        capture_point_send_event7(arg0, value);
        linked[0x2DD] = value;
    }
}
