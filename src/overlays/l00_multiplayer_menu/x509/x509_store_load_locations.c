/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_0053C890();
extern s32 func_0053CF40();
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 X509_LOOKUP_shutdown(s32, s32, s32, s32, s32);
extern s32 X509_STORE_add_lookup(s32, s32);

/* Loads certificates from a file and a directory into a store. Returns 0 if neither is given or
   neither loads. */
s32 X509_STORE_load_locations(s32 store, s32 file, s32 directory) {
    s32 dir_result;
    s32 file_result;
    s32 lookup;

    file_result = -1;
    dir_result = -1;
    if (file != 0) {
        lookup = X509_STORE_add_lookup(store, func_0053CF40());
        if (lookup == 0) {
            return 0;
        }
        file_result = X509_LOOKUP_shutdown(lookup, 1, file, 1, 0);
    }
    if (directory != 0) {
        lookup = X509_STORE_add_lookup(store, func_0053C890());
        if (lookup == 0) {
            return 0;
        }
        dir_result = X509_LOOKUP_shutdown(lookup, 2, directory, 1, 0);
    }
    if (file_result == -1) {
        if (dir_result == file_result) {
            ERR_put_error(0xB, 0xE2, 0x9E, 0, 0);
            return 0;
        }
    }
    if (file_result == 0) {
        if (dir_result == 0) {
            return 0;
        }
        if (dir_result == -1) {
            return 0;
        }
    }
    if (file_result == -1) {
        if (dir_result == 0) {
            return 0;
        }
    }
    if ((file_result > 0 && dir_result == -1) || (file_result == -1 && dir_result > 0)) {
        return (dir_result < file_result) ? file_result : dir_result;
    }
    return 1;
}
