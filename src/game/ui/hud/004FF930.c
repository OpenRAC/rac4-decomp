#include "common.h"

/* Clears the page pointer of a page handle and returns the handle. */
s32 *func_004FF930(s32 *page) {
    *page = 0;
    return page;
}
