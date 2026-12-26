#include "common.h"
#include "names/game.h"

extern s32 squad_item_is_owned(s32 index);

/* Tells whether the given command number is available: some always are, 0 and 13 never, and
   others depend on a squad flag. */
s32 squad_command_is_available(s32 command)
{
    switch (command) {
    case 0:
        return 0;
    case 1:
    case 2:
    case 3:
    case 7:
    case 8:
    case 9:
    case 10:
        return 1;
    case 4:
        return squad_item_is_owned(6);
    case 5:
        return squad_item_is_owned(7);
    case 6:
        return squad_item_is_owned(9);
    case 11:
        return squad_item_is_owned(8);
    case 12:
        return squad_item_is_owned(4) || squad_item_is_owned(5);
    case 13:
        return 0;
    }
    return 0;
}
