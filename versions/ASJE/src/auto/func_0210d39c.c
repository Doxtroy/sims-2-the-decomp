/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s8 sign;
    u8 unk_01;
    s16 exponent;
    u8 length;
    u8 text[32];
} Decimal;

/* Rounds a decimal number up at its last digit, carrying to the left (MSL ansi_fp). */
void func_0210d39c(Decimal *d, s32 digits) {
    u8 *first = d->text;
    u8 *p     = first + digits - 1;

    while (1) {
        if (*p < 9) {
            *p += 1;
            break;
        }
        if (p == first) {
            *p = 1;
            d->exponent += 1;
            break;
        }
        *p-- = 0;
    }
}
