/* compiler: 1.2/sp2p3 */
/* printf "%a" / "%A" conversion: writes num as a hexadecimal float, backwards from buff_end */
typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    char fill_char;
    char unk_07;
    int field_width;
    int precision;
} print_format;

typedef struct decimal {
    unsigned char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unused;
    } sig;
} decimal;

typedef struct decform {
    char style;
    char unused;
    short digits;
} decform;

enum {
    only_minus   = 0,
    sign_always  = 1,
    space_holder = 2
};
enum {
    left_justification  = 0,
    right_justification = 1,
    zero_fill           = 2
};
enum {
    normal_argument = 0
};

extern void func_0210c8fc(const decform *f, double x, decimal *d);
extern double func_0210c1e8(double x);
extern char *func_0210a560(char *dst, const char *src);
extern char *func_021099f4(long num, char *buff_end, print_format format);
extern const char data_02138f0c[];
extern const char data_02138edc[];
extern const char data_02138ee4[];
extern const char data_02138eec[];
extern const char data_02138ef0[];
extern const char data_02138ef4[];
extern const char data_02138efc[];
extern const char data_02138f04[];
extern const char data_02138f08[];

char *func_0210934c(double num, char *buff_end, print_format format) {
    decform form;
    print_format exp_format;
    decimal dec;
    char *p;
    int i;
    unsigned char *q;
    unsigned char *bytes;
    unsigned char digit;
    int n;
    int bit;
    unsigned long exp;
    unsigned char tmp;

    if (format.precision > 509) {
        return 0;
    }

    form.style  = 0;
    form.digits = 32;
    func_0210c8fc(&form, num, &dec);

    if (0.0 == func_0210c1e8(num)) {
        p = buff_end - 6;
        func_0210a560(p, data_02138f0c);
        return p;
    }

    if (dec.sig.text[0] == 'I') {
        if (dec.sgn) {
            p = buff_end - 5;
            if (format.conversion_char == 'A') {
                func_0210a560(p, data_02138edc);
            } else {
                func_0210a560(p, data_02138ee4);
            }
        } else {
            p = buff_end - 4;
            if (format.conversion_char == 'A') {
                func_0210a560(p, data_02138eec);
            } else {
                func_0210a560(p, data_02138ef0);
            }
        }
        return p;
    }

    if (dec.sig.text[0] == 'N') {
        if (dec.sgn) {
            p = buff_end - 5;
            if (format.conversion_char == 'A') {
                func_0210a560(p, data_02138ef4);
            } else {
                func_0210a560(p, data_02138efc);
            }
        } else {
            p = buff_end - 4;
            if (format.conversion_char == 'A') {
                func_0210a560(p, data_02138f04);
            } else {
                func_0210a560(p, data_02138f08);
            }
        }
        return p;
    }

    exp_format.justification_options = right_justification;
    exp_format.sign_options          = sign_always;
    exp_format.precision_specified   = 0;
    exp_format.alternate_form        = 0;
    exp_format.argument_options      = normal_argument;
    exp_format.field_width           = 0;
    exp_format.precision             = 1;
    exp_format.conversion_char       = 'd';

    /* to big endian, so that the bits can be read from the sign down */
    q = (unsigned char *) &num;
    for (i = 0; i < 4; i++) {
        tmp      = q[i];
        q[i]     = q[7 - i];
        q[7 - i] = tmp;
    }

    exp = (((unsigned char *) &num)[0] << 25) | (((unsigned char *) &num)[1] << 17);
    exp = (exp >> 21) & 0x7ff;
    p   = func_021099f4(exp - 1023, buff_end, exp_format);

    if (format.conversion_char == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }

    bytes = (unsigned char *) &num;
    bit   = format.precision * 4 + 11;
    for (n = format.precision; n >= 1; n--) {
        if (bit < 64) {
            digit = bytes[bit >> 3] >> (7 - (bit & 7));
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                digit |= (bytes[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
            }
            digit &= 0xf;
            if (digit < 10) {
                digit += '0';
            } else if (format.conversion_char == 'a') {
                digit += 'a' - 10;
            } else {
                digit += 'A' - 10;
            }
        } else {
            digit = '0';
        }
        *--p = digit;
        bit -= 4;
    }

    if (format.precision || format.alternate_form) {
        *--p = '.';
    }
    *--p = '1';
    if (format.conversion_char == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }
    *--p = '0';

    if (dec.sgn) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }
    return p;
}
