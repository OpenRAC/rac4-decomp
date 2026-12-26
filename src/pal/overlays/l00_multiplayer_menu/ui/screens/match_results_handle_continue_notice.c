#include "common.h"
#include "pal/request_761c88.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 libc_sscanf(void *, const char *, ...);
extern char match_results_destination_format[];

s32 D_L00_002211C8 = -1;
s32 D_L00_002211CC = -1;

u8 D_L00_002211D1 = 0;
u8 D_L00_002211D0 = 0;

/* PAL: from rac3-decomp's func_L04_003796C8 */
s32 match_results_handle_continue_notice(void) {
    D_L00_002211D0 = 1;
    D_L00_002211D1 = 1;
    return 2;
}

/* Scan a request's text into two words; store -1 in both when the scan does not return 2. */
s32 match_results_handle_destination_notice(s32 unused, PalRequest761C88 *request) {
    s32 count;

    count = libc_sscanf(request->text_1b, match_results_destination_format, &D_L00_002211C8, &D_L00_002211CC);
    if (count != 2) {
        D_L00_002211C8 = -1;
        D_L00_002211CC = -1;
    }
    D_L00_002211D1 = 0;
    return 2;
}
