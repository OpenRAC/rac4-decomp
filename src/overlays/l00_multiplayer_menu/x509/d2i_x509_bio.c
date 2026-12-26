#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_00530560[];
extern s32 d2i_x509_callback[];
extern s32 ASN1_d2i_bio(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3);

/* Initializes the multiplayer menu tables: passes the two data block addresses plus the two caller arguments to the setup routine. */
s32 d2i_X509_bio(s32 arg0, s32 arg1) {
    return ASN1_d2i_bio(D_00530560, d2i_x509_callback, arg0, arg1);
}
