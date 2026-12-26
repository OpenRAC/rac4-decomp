/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char str_common_name_2[];
extern char dnas_common_name_short[];
extern char str_surname[];
extern char dnas_surname_short[];
extern char str_serial_number[];
extern char dnas_serial_number_short[];
extern char str_country_name[];
extern char dnas_country_name_short[];
extern char str_locality_name[];
extern char dnas_locality_name_short[];
extern char str_state_or_province_name[];
extern char dnas_state_or_province_short[];
extern char str_organization_name[];
extern char dnas_organization_name_short[];
extern char str_organizational_unit_name[];
extern char dnas_organizational_unit_short[];
extern char str_title[];
extern char dnas_title_short[];
extern char str_description[];
extern char dnas_description_short[];
extern char str_given_name[];
extern char dnas_given_name_short[];
extern char str_initials[];
extern char dnas_initials_short[];
extern char str_unique_identifier[];
extern char str_uid[];

/* Return the long or short label (short_name set) of a three byte X.520 attribute
 * identifier, or null when it is not one of the thirteen known. */
char *dnas_attribute_get_label(u8 *oid, s32 length, s32 short_name) {
    if (length != 3) {
        return 0;
    }
    if (oid[0] != 0x55 || oid[1] != 4) {
        return 0;
    }
    switch (oid[2]) {
    case 3:
        return short_name == 0 ? str_common_name_2 : dnas_common_name_short;
    case 4:
        return short_name == 0 ? str_surname : dnas_surname_short;
    case 5:
        return short_name == 0 ? str_serial_number : dnas_serial_number_short;
    case 6:
        return short_name == 0 ? str_country_name : dnas_country_name_short;
    case 7:
        return short_name == 0 ? str_locality_name : dnas_locality_name_short;
    case 8:
        return short_name == 0 ? str_state_or_province_name : dnas_state_or_province_short;
    case 10:
        return short_name == 0 ? str_organization_name : dnas_organization_name_short;
    case 11:
        return short_name == 0 ? str_organizational_unit_name : dnas_organizational_unit_short;
    case 12:
        return short_name == 0 ? str_title : dnas_title_short;
    case 13:
        return short_name == 0 ? str_description : dnas_description_short;
    case 42:
        return short_name == 0 ? str_given_name : dnas_given_name_short;
    case 43:
        return short_name == 0 ? str_initials : dnas_initials_short;
    case 45:
        return short_name == 0 ? str_unique_identifier : str_uid;
    }
    return 0;
}
