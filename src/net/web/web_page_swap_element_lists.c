#include "common.h"
#include "names/net.h"

/* Swaps the page's shown and pending element lists (at 0x6358 and 0x635C). */
void web_page_swap_element_lists(void *page) {
    u8 *second_list;
    u8 *first_list;

    first_list = (u8 *)page + 0x5B48;
    second_list = (u8 *)page + 0x5F50;
    if (*(u8 **)((u8 *)page + 0x635C) == first_list) {
        *(u8 **)((u8 *)page + 0x635C) = second_list;
        *(u8 **)((u8 *)page + 0x6358) = first_list;
        return;
    }
    *(u8 **)((u8 *)page + 0x635C) = first_list;
    *(u8 **)((u8 *)page + 0x6358) = second_list;
}
