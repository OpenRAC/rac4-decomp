/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE 256/268. For command 11, the compiler uses a signed word load. Retail loads the 64-bit field, sign-extends its low word, then moves the result.
 * Compare with: python tools/check_func.py --version pal func_L00_004FEAE0 nonmatching/pal/l00_multiplayer_menu/func_L00_004FEAE0.c --diff
 */
#include "common.h"

typedef struct MenuEntryArray MenuEntryArray;

typedef struct {
    u64 f00;
    u8 pad08[0x110];
    u32 f118;
    u32 f11C;
} ConnectionState;

typedef struct {
    u8 pad00[0x54];
    ConnectionState *state;
    u8 pad58[0x30];
    MenuEntryArray *f88;
} Connection;

extern MenuEntryArray *func_L00_00508528(s32 initialCount);
extern s32 func_L00_005086E0(MenuEntryArray *array, void *entry);
extern void func_L00_004F7FC0(void *entry);
extern void func_L00_00508810(MenuEntryArray *array, void (*release)(void *));
extern void func_L00_004F7EA0(void *entry);

s64 func_L00_004FEAE0(Connection *connection, s32 command, s32 unused, void *entry)
{
    s64 result = 0;

    switch (command) {
    case 7:
        break;
    case 8:
        result = (s32)connection->state->f11C;
        break;
    case 9:
        result = (s32)connection->state->f11C;
        connection->state->f11C = 0;
        break;
    case 10:
        result = (s32)connection->state->f118;
        break;
    case 11:
        return (s32)connection->state->f00;
    case 17:
        if (connection->f88 == NULL) {
            connection->f88 = func_L00_00508528(0);
            if (connection->f88 == NULL) {
                return 0;
            }
        }
        if (func_L00_005086E0(connection->f88, entry) > 0) {
            result = 1;
            func_L00_004F7FC0(entry);
        }
        break;
    case 18:
        if (connection->f88 != NULL) {
            func_L00_00508810(connection->f88, func_L00_004F7EA0);
            connection->f88 = NULL;
        }
        result = 1;
        break;
    default:
        break;
    }
    return result;
}
