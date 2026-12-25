#include "common.h"

extern void func_00453658(s32, s32);
s32 D_2206C4 = 0;
s32 D_2206D0 = 0;
s32 D_2206C8 = 0;
s32 D_2206D4 = 0;
s32 D_2206C0 = 0;
s32 D_2206CC = 0;
s32 D_2206E0 = 0;
s32 D_2206DC = 0;
s32 D_2206D8 = 0;

/* Stores three address and size pairs, clears a related set of counters and calls func_00453658
   on each pair. */
void func_004E4CD8(s32 first_address, s32 first_size, s32 second_address, s32 second_size, s32 third_address, s32 third_size) {
    D_2206C4 = second_address;
    D_2206D0 = second_size;
    D_2206C8 = third_address;
    D_2206D4 = third_size;
    D_2206C0 = first_address;
    D_2206CC = first_size;
    D_2206E0 = 0;
    D_2206DC = 0;
    D_2206D8 = 0;
    func_00453658(first_address, first_size);
    func_00453658(D_2206C4, D_2206D0);
    func_00453658(D_2206C8, D_2206D4);
}
