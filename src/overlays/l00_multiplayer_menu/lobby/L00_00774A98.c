#include "common.h"

extern u8 D_00172434[];
extern s32 func_0015DA28(void);
extern void func_01ED5D68(void);
extern void func_L00_0077A178(void *);

/* Stops the network lobby: clears a profile byte, shuts down the lobby's connection if flagged,
   then shuts down networking. Returns 1. */
s32 func_L00_00774A98(void *lobby) {
    void *connection;

    D_00172434[0] = 0;
    connection = *(void **)((u8 *)lobby + 0x64);
    if (*(u8 *)((u8 *)connection + 0x11E) != 0) {
        func_L00_0077A178(connection);
    }
    func_01ED5D68();
    func_0015DA28();
    return 1;
}
