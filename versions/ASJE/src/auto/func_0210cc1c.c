/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020ae19c from pokemon-dash/src/auto/func_020ae19c.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short u16;
typedef struct {
    u16 v[19];
} Big;
extern int func_0210cffc(Big *, void *, int);
extern int func_0210d0c0(Big *, Big *, Big *);
extern u16 data_02138f14[];
extern u16 data_02138f44[];
extern u16 data_02138f6c[];
extern u16 data_02138f84[];
extern u16 data_02138f94[];
extern u16 data_02138f9c[];
extern u16 data_02138fa4[];
extern u16 data_02138fac[];
extern u16 data_02138fb4[];
extern u16 data_02138fb8[];
extern u16 data_02138fbc[];
extern u16 data_02138fc0[];
extern u16 data_02138fc4[];
extern u16 data_02138fc8[];
extern u16 data_02138fcc[];
extern u16 data_02138fd0[];
extern u16 data_02138fd4[];
extern u16 data_02138fd8[];
extern u16 data_02138fdc[];
extern u16 data_02138fe0[];
extern u16 data_02138fe4[];
int func_0210cc1c(Big *arg0, int arg1) {
    Big a;
    Big b;
    int t;
    switch (arg1) {
        case -64:
            return func_0210cffc(arg0, data_02138f14, -20);
        case -53:
            return func_0210cffc(arg0, data_02138f44, -16);
        case -32:
            return func_0210cffc(arg0, data_02138f6c, -10);
        case -16:
            return func_0210cffc(arg0, data_02138f84, -5);
        case -8:
            return func_0210cffc(arg0, data_02138f94, -3);
        case -7:
            return func_0210cffc(arg0, data_02138f9c, -3);
        case -6:
            return func_0210cffc(arg0, data_02138fa4, -2);
        case -5:
            return func_0210cffc(arg0, data_02138fac, -2);
        case -4:
            return func_0210cffc(arg0, data_02138fb4, -2);
        case -3:
            return func_0210cffc(arg0, data_02138fb8, -1);
        case -2:
            return func_0210cffc(arg0, data_02138fbc, -1);
        case -1:
            return func_0210cffc(arg0, data_02138fc0, -1);
        case 0:
            return func_0210cffc(arg0, data_02138fc4, 0);
        case 1:
            return func_0210cffc(arg0, data_02138fc8, 0);
        case 2:
            return func_0210cffc(arg0, data_02138fcc, 0);
        case 3:
            return func_0210cffc(arg0, data_02138fd0, 0);
        case 4:
            return func_0210cffc(arg0, data_02138fd4, 1);
        case 5:
            return func_0210cffc(arg0, data_02138fd8, 1);
        case 6:
            return func_0210cffc(arg0, data_02138fdc, 1);
        case 7:
            return func_0210cffc(arg0, data_02138fe0, 2);
        case 8:
            return func_0210cffc(arg0, data_02138fe4, 2);
        default:
            func_0210cc1c(&a, (int) (arg1 + ((unsigned) (arg1 & 0x80000000) >> 31)) >> 1);
            func_0210d0c0(arg0, &a, &a);
            t = arg1 & 1;
            if (t == 0) {
                return t;
            }
            b = *arg0;
            if (arg1 > 0) {
                func_0210cffc(&a, data_02138fc8, 0);
            } else {
                func_0210cffc(&a, data_02138fc0, -1);
            }
            return func_0210d0c0(arg0, &b, &a);
    }
}
