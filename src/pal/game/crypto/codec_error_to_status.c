/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Translates encoder errors 0x258 and 0x800 to 0x809 into library status codes; other codes pass
   through. */
s32 codec_error_to_status(s32 error)
{
    switch (error) {
    case 0x258:
        return 0x206;
    case 0x800:
        return 0x20D;
    case 0x801:
    case 0x805:
    case 0x806:
    case 0x807:
    case 0x808:
        return 0x20C;
    case 0x802:
        return 0x218;
    case 0x803:
        return 0x206;
    case 0x804:
    case 0x809:
        return 0x208;
    }
    return error;
}
