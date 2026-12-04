/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE 284/272 with ee29. The final flush becomes a sibling jump. The stock SN profile is 276 bytes.
 * Compare with: python tools/check_func.py --version pal func_L00_00500AF8 nonmatching/pal/l00_multiplayer_menu/func_L00_00500AF8.c --diff
 */
#include "pal/menu_connection.h"
#include "pal/menu_packet.h"

extern s32 func_L00_00507BD0(PalMenuPacketContext *, PalMenuSession *);
extern s32 func_L00_004FAFF0(s32 *, s32, s32, const char *, s32);
extern void func_L00_00507E38(PalMenuSession *);
extern const char D_L00_004ACB88[];

typedef s32 (*PalPacketNotify)(PalMenuConnection *, PalMenuSession *);

/* Notify the packet when the session is live, then flush once every requested flag is set. */
void func_L00_00500AF8(PalMenuConnection *connection, s32 flags) {
    if (*(s32 *)((u8 *)connection->fB0 + 0x44) == 0) {
        return;
    }
    if ((*(s32 *)((u8 *)connection->fDC + 0x30) & flags) != 0 &&
        *(s32 *)((u8 *)connection + 0x5C) == 0) {
        if (func_L00_00507BD0(connection->fDC, connection->fB0) != 0 &&
            *(PalPacketNotify *)((u8 *)connection->fDC + 0x40) != NULL) {
            func_L00_004FAFF0(&connection->fB0->f98, 1, 0xE, D_L00_004ACB88, 0x71F);
            if ((*(PalPacketNotify *)((u8 *)connection->fDC + 0x40))(connection, connection->fB0) == 0) {
                func_L00_00507E38(connection->fB0);
            }
        }
    }
    if (*(s32 *)((u8 *)connection->fDC + 0x30) & 0x80) {
        return;
    }
    if ((*(s32 *)((u8 *)connection->fDC + 0x30) & flags) != flags) {
        return;
    }
    if (flags & 1) {
        if (*(u8 *)((u8 *)connection->fDC + 0x54) == 0xFF) {
            goto flush;
        }
    } else if (*(u8 *)((u8 *)connection->fDC + 0x60) == 0xFF) {
        goto flush;
    }
    return;
flush:
    func_L00_00507FF0(connection->fDC, 1);
}
