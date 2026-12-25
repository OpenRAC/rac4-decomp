/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004C27E0. */
#include "menu_entry_array.h"
#include "names/pal/levels.h"

typedef struct {
    s64 flags;
    u8 pad08[0x110];
    s32 totalRenegotiations;
    s32 renegotiations;
} MenuConnectionControlState;

typedef struct {
    u8 pad00[0x54];
    MenuConnectionControlState *state;
    u8 pad58[0x30];
    MenuEntryArray *certificates;
} MenuConnectionControl;

extern MenuEntryArray *func_L00_00508528__pal(s32 initialCount);
extern s32 func_L00_005086E0(MenuEntryArray *array, void *entry);
extern void func_L00_004F7FC0(void *entry);
extern void func_L00_00508810(MenuEntryArray *array, MenuEntryRelease release);
extern void func_L00_004F7EA0(void *entry);

/* Handles SSLv3 connection control commands: reads or resets the renegotiation counters, reads
   the flags, and adds a certificate to, or frees, the connection's extra certificate list.
   Returns the value asked for, or 1 on success. */
s32 ssl3_ctrl(MenuConnectionControl *connection, s32 command, s32 unused, void *entry)
{
    s32 result = 0;

    switch (command) {
    case 7:
        break;
    case 8:
        result = connection->state->renegotiations;
        break;
    case 9:
        result = connection->state->renegotiations;
        connection->state->renegotiations = 0;
        break;
    case 10:
        result = connection->state->totalRenegotiations;
        break;
    case 11:
        result = (s32)connection->state->flags;
        break;
    case 17:
        if (connection->certificates == NULL &&
            (connection->certificates = func_L00_00508528__pal(0)) == NULL) {
            return 0;
        }
        if (func_L00_005086E0(connection->certificates, entry) > 0) {
            func_L00_004F7FC0(entry);
            result = 1;
        }
        break;
    case 18:
        if (connection->certificates != NULL) {
            func_L00_00508810(connection->certificates, func_L00_004F7EA0);
            connection->certificates = NULL;
        }
        result = 1;
        break;
    }
    return result;
}
