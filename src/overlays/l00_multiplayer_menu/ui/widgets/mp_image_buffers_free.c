/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Clears the two menu slot globals and the D_00220C2C word, then starts the
   multiplayer menu: initialises slot 1, loads the menu data and enters the
   menu loop. */
s32 D_00220C28 = 0;
s32 D_00220C38 = 0;
extern s32 D_00220C2C[];
extern void func_L00_00678DA0(void);
extern void func_L00_00678EB8(void);
extern void func_L00_006790B0(s32);

/* Clears the two image buffer pointers and the load address, waits for the packet, then
   reinitializes the video buffers. */
void mp_image_buffers_free(void) {
    D_00220C28 = 0;
    D_00220C2C[0] = 0;
    D_00220C38 = 0;
    func_L00_006790B0(1);
    func_L00_00678DA0();
    func_L00_00678EB8();
}
