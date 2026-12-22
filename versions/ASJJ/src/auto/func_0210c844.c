/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
/* func_020ae19c from pokemon-dash/src/auto/func_020ae19c.c (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef unsigned short u16;
typedef struct {
    u16 v[19];
} Big;
extern int func_0210cc24(Big *, void *, int);
extern int func_0210cce8(Big *, Big *, Big *);
extern u16 data_02138b40[];
extern u16 data_02138b70[];
extern u16 data_02138b98[];
extern u16 data_02138bb0[];
extern u16 data_02138bc0[];
extern u16 data_02138bc8[];
extern u16 data_02138bd0[];
extern u16 data_02138bd8[];
extern u16 data_02138be0[];
extern u16 data_02138be4[];
extern u16 data_02138be8[];
extern u16 data_02138bec[];
extern u16 data_02138bf0[];
extern u16 data_02138bf4[];
extern u16 data_02138bf8[];
extern u16 data_02138bfc[];
extern u16 data_02138c00[];
extern u16 data_02138c04[];
extern u16 data_02138c08[];
extern u16 data_02138c0c[];
extern u16 data_02138c10[];
int func_0210c844(Big *arg0, int arg1) {
    Big a;
    Big b;
    int t;
    switch (arg1) {
        case -64:
            return func_0210cc24(arg0, data_02138b40, -20);
        case -53:
            return func_0210cc24(arg0, data_02138b70, -16);
        case -32:
            return func_0210cc24(arg0, data_02138b98, -10);
        case -16:
            return func_0210cc24(arg0, data_02138bb0, -5);
        case -8:
            return func_0210cc24(arg0, data_02138bc0, -3);
        case -7:
            return func_0210cc24(arg0, data_02138bc8, -3);
        case -6:
            return func_0210cc24(arg0, data_02138bd0, -2);
        case -5:
            return func_0210cc24(arg0, data_02138bd8, -2);
        case -4:
            return func_0210cc24(arg0, data_02138be0, -2);
        case -3:
            return func_0210cc24(arg0, data_02138be4, -1);
        case -2:
            return func_0210cc24(arg0, data_02138be8, -1);
        case -1:
            return func_0210cc24(arg0, data_02138bec, -1);
        case 0:
            return func_0210cc24(arg0, data_02138bf0, 0);
        case 1:
            return func_0210cc24(arg0, data_02138bf4, 0);
        case 2:
            return func_0210cc24(arg0, data_02138bf8, 0);
        case 3:
            return func_0210cc24(arg0, data_02138bfc, 0);
        case 4:
            return func_0210cc24(arg0, data_02138c00, 1);
        case 5:
            return func_0210cc24(arg0, data_02138c04, 1);
        case 6:
            return func_0210cc24(arg0, data_02138c08, 1);
        case 7:
            return func_0210cc24(arg0, data_02138c0c, 2);
        case 8:
            return func_0210cc24(arg0, data_02138c10, 2);
        default:
            func_0210c844(&a, (int) (arg1 + ((unsigned) (arg1 & 0x80000000) >> 31)) >> 1);
            func_0210cce8(arg0, &a, &a);
            t = arg1 & 1;
            if (t == 0) {
                return t;
            }
            b = *arg0;
            if (arg1 > 0) {
                func_0210cc24(&a, data_02138bf4, 0);
            } else {
                func_0210cc24(&a, data_02138bec, -1);
            }
            return func_0210cce8(arg0, &b, &a);
    }
}
