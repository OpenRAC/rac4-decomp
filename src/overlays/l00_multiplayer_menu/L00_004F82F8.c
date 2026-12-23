/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern char D_004AC140[];
extern char D_004AC150[];
extern char D_004AC158[];
extern char D_004AC160[];
extern char D_004AC168[];
extern char D_004AC178[];
extern char D_004AC180[];
extern char D_004AC190[];
extern char D_004AC198[];
extern char D_004AC1A8[];
extern char D_004AC1B0[];
extern char D_004AC1C8[];
extern char D_004AC1D0[];
extern char D_004AC1E8[];
extern char D_004AC1F0[];
extern char D_004AC208[];
extern char D_004AC210[];
extern char D_004AC218[];
extern char D_004AC220[];
extern char D_004AC230[];
extern char D_004AC238[];
extern char D_004AC248[];
extern char D_004AC250[];
extern char D_004AC260[];
extern char D_004AC268[];
extern char D_004AC280[];

/* Return the long or short label (short_name set) of a three byte X.520 attribute
 * identifier, or null when it is not one of the thirteen known. */
char *func_L00_004F82F8(u8 *oid, s32 length, s32 short_name) {
    if (length != 3) {
        return 0;
    }
    if (oid[0] != 0x55 || oid[1] != 4) {
        return 0;
    }
    switch (oid[2]) {
    case 3:
        return short_name == 0 ? D_004AC140 : D_004AC150;
    case 4:
        return short_name == 0 ? D_004AC158 : D_004AC160;
    case 5:
        return short_name == 0 ? D_004AC168 : D_004AC178;
    case 6:
        return short_name == 0 ? D_004AC180 : D_004AC190;
    case 7:
        return short_name == 0 ? D_004AC198 : D_004AC1A8;
    case 8:
        return short_name == 0 ? D_004AC1B0 : D_004AC1C8;
    case 10:
        return short_name == 0 ? D_004AC1D0 : D_004AC1E8;
    case 11:
        return short_name == 0 ? D_004AC1F0 : D_004AC208;
    case 12:
        return short_name == 0 ? D_004AC210 : D_004AC218;
    case 13:
        return short_name == 0 ? D_004AC220 : D_004AC230;
    case 42:
        return short_name == 0 ? D_004AC238 : D_004AC248;
    case 43:
        return short_name == 0 ? D_004AC250 : D_004AC260;
    case 45:
        return short_name == 0 ? D_004AC268 : D_004AC280;
    }
    return 0;
}
