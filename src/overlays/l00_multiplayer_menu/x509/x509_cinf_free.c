/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void func_00530210(s32);
extern void func_005362F8(s32);
extern void func_00542440(s32);
extern void func_L00_00508310(s32, void *);
extern void X509_PUBKEY_free(s32);
extern void X509_NAME_free(s32);
extern s32 X509_EXTENSION_free[];
/* Frees a certificate-info object and everything it owns; a null pointer is ignored. */
void X509_CINF_free(void *cinf) {
    if (cinf != 0) {
        func_005362F8(*(s32 *)((u8 *)cinf + 0));
        func_005362F8(*(s32 *)((u8 *)cinf + 4));
        func_00542440(*(s32 *)((u8 *)cinf + 8));
        X509_NAME_free(*(s32 *)((u8 *)cinf + 0xC));
        func_00530210(*(s32 *)((u8 *)cinf + 0x10));
        X509_NAME_free(*(s32 *)((u8 *)cinf + 0x14));
        X509_PUBKEY_free(*(s32 *)((u8 *)cinf + 0x18));
        func_005362F8(*(s32 *)((u8 *)cinf + 0x1C));
        func_005362F8(*(s32 *)((u8 *)cinf + 0x20));
        func_L00_00508310(*(s32 *)((u8 *)cinf + 0x24), X509_EXTENSION_free);
        func_004FAD28(cinf);
    }
}
