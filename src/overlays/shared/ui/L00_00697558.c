#include "common.h"

/* Stores a value at +0x2674 of the GUI page held by the handle and returns the page. */
s32 func_L00_00697558(char **page_handle,s32 value) {
    char *page = *page_handle;
    *(s32 *)(page + 9844) = value;
    return (s32)page;
}
