/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_0071BE80(s32);
s32 func_L00_00717C68();
s32 func_L00_0071B478();

/* Closes the player join screen: runs the base menu close and tears down the player previews. */
void func_L00_00747398(s32 menu) {
    func_L00_0071B478();
    func_0071BE80(menu);
    func_L00_00717C68();
}
