/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004F3390 (src/levels/39_multiplayer_menu/L39_004F3390.c, GPL-3.0), the same code in both games. */

typedef struct {
    s32 version;
    s32 serial_number;
    s32 signature_algorithm;
    s32 issuer;
    s32 validity;
    s32 subject;
    s32 public_key;
    s32 issuer_unique_id;
    s32 subject_unique_id;
    s32 extensions;
} X509Cinf;
extern X509Cinf *crypto_malloc(s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ASN1_STRING_type_new(s32);
extern s32 func_L00_005423D8(void);
extern s32 X509_NAME_new(void);
extern s32 func_L00_00530190(void);
extern s32 func_L00_0052F9C0(void);
/* Allocates an empty certificate-info object (0x28 bytes) with its serial number, signature
   algorithm, issuer, validity, subject and public key. Returns it, or null on failure. */
X509Cinf *X509_CINF_new(void) {
    X509Cinf *cinf = crypto_malloc(0x28);
    if (cinf == 0) {
        s32 err[12];
        err[11] = 0x76;
        ERR_put_error(13, 204, 33, 0, 0);
        return 0;
    }
    cinf->version = 0;
    if (!(cinf->serial_number = ASN1_STRING_type_new(2))) return 0;
    if (!(cinf->signature_algorithm = func_L00_005423D8())) return 0;
    if (!(cinf->issuer = X509_NAME_new())) return 0;
    if (!(cinf->validity = func_L00_00530190())) return 0;
    if (!(cinf->subject = X509_NAME_new())) return 0;
    if (!(cinf->public_key = func_L00_0052F9C0())) return 0;
    cinf->issuer_unique_id = 0;
    cinf->subject_unique_id = 0;
    cinf->extensions = 0;
    return cinf;
}
