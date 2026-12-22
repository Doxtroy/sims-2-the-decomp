/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Params {
    s32 unk_00;
    s32 unk_04;
    void *unk_08;
    s32 unk_0C;
} Params;

void *func_020190f8(void *, Params *);
void *func_02019418(void *, Params *);
void *func_02019608(void *, Params *);
void *func_02019774(void *, Params *);
void *func_02019c0c(void *, Params *);
void *func_0201a424(void *, Params *);
void *func_0201af70(void *, Params *);
void *func_0201c774(void *, Params *);
void *func_0201cba8(void *, Params *);
void *func_0201cfec(void *, Params *);
void *func_0201d4a4(void *, Params *);
void *func_0201d7a4(void *, Params *);
void *func_0201dc30(void *, Params *);
void *func_0201e164(void *, Params *);
void *func_0201e340(void *, Params *);
void *func_0202110c(void *, Params *);
void *func_0202490c(void *, Params *);
void *func_02025134(void *, Params *);
void *func_02025a7c(void *, Params *);
void *func_020261bc(void *, Params *);
void *func_0202632c(void *, Params *);
void *func_020268e8(void *, Params *, s32);
void *func_02026bc0(void *, Params *);
void *func_02026e4c(void *, Params *);
void *func_020270f8(void *, Params *);
void *func_020272b8(void *, Params *);
void *func_020274c4(void *, Params *);
void *func_02027694(void *, Params *);
void *func_020278ac(void *, Params *);
void *func_02027cdc(void *, Params *);
void *func_02028220(void *, Params *);
void *func_02028424(void *, Params *);
void *func_020286b8(void *, Params *);
void *func_02028878(void *, Params *);
void *func_02028a4c(void *, Params *);
void *func_02028c30(void *, Params *);
void *func_02029344(void *, Params *);
void *func_02029ad0(void *, Params *);
void *func_0202a7d4(void *, Params *);
void *func_0202ad78(void *, Params *);
void *func_0202b43c(void *, Params *);
void *func_0202b6fc(void *, Params *);
void *func_0202ba7c(void *, Params *);
void *func_0202bdcc(void *, Params *);
void *func_0202c134(void *, Params *);
void *func_0202c360(void *, Params *);
void *func_0202c664(void *, Params *);
void *func_0202cb44(void *, Params *);
void *func_0202cec0(void *, Params *);
void *func_0202d240(void *, Params *);
void *func_0202d9bc(void *, Params *);
void *func_0202e070(void *, Params *);
void *func_0202e330(void *, Params *);
void *func_0202e608(void *, Params *);
void *func_0202efe0(void *, Params *);
void *func_0202f5f4(void *, Params *);
void *func_0202fc78(void *, Params *);
void *func_02030094(void *, Params *);
void *func_02030214(void *, Params *);
void *func_020303d0(void *, Params *);
void *func_02030cc8(void *, Params *);
void *func_02031474(void *, Params *);
void *func_0203166c(void *, Params *);
void *func_02031b6c(void *, Params *);
void *func_02034a24(void *, Params *);
void *func_02034f00(void *, Params *);
void *func_02036458(void *, Params *);
void *func_02036bc0(void *, Params *);
void *func_02037970(void *, Params *);
void *func_020383bc(void *, Params *);
void *func_02038a20(void *, Params *);
void *func_02039680(void *, Params *);
void *func_02039cd4(void *, Params *);
void *func_0203a5f8(void *, Params *);
void *func_020468a0(s32, s32, s32);

void *func_01ff9ad0(void *arg0, u32 arg1, s32 arg2, s32 arg3) {
    Params p;
    void *obj;

    p.unk_08 = arg0;
    p.unk_00 = M2C_FIELD(arg0, s32 *, 0x4C);
    p.unk_04 = arg2;
    p.unk_0C = arg3;
    obj      = 0;
    switch (arg1) {
        case 1:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02019418(obj, &p);
            }
            break;
        case 3:
            obj = func_020468a0(0x54, 1, 4);
            if (obj != 0) {
                obj = func_0201cfec(obj, &p);
            }
            break;
        case 4:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02019774(obj, &p);
            }
            break;
        case 5:
            obj = func_020468a0(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0201e340(obj, &p);
            }
            break;
        case 12:
            obj = func_020468a0(0x50, 1, 4);
            if (obj != 0) {
                obj = func_0202110c(obj, &p);
            }
            break;
        case 6:
            obj = func_020468a0(0x54, 1, 4);
            if (obj != 0) {
                obj = func_0201a424(obj, &p);
            }
            break;
        case 2:
            obj = func_020468a0(0x44, 1, 4);
            if (obj != 0) {
                obj = func_020190f8(obj, &p);
            }
            break;
        case 7:
            obj = func_020468a0(0x84, 1, 4);
            if (obj != 0) {
                obj = func_02034a24(obj, &p);
            }
            break;
        case 8:
            obj = func_020468a0(0x60, 1, 4);
            if (obj != 0) {
                obj = func_020268e8(obj, &p, 0);
            }
            break;
        case 9:
            obj = func_020468a0(0x60, 1, 4);
            if (obj != 0) {
                obj = func_020268e8(obj, &p, 1);
            }
            break;
        case 13:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_020272b8(obj, &p);
            }
            break;
        case 10:
            obj = func_020468a0(0x64, 1, 4);
            if (obj != 0) {
                obj = func_0201af70(obj, &p);
            }
            break;
        case 11:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02026e4c(obj, &p);
            }
            break;
        case 14:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02029344(obj, &p);
            }
            break;
        case 15:
            obj = func_020468a0(0x50, 1, 4);
            if (obj != 0) {
                obj = func_0202a7d4(obj, &p);
            }
            break;
        case 16:
            obj = func_020468a0(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_02019c0c(obj, &p);
            }
            break;
        case 17:
            obj = func_020468a0(0x38, 1, 4);
            if (obj != 0) {
                obj = func_020383bc(obj, &p);
            }
            break;
        case 18:
            obj = func_020468a0(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02039cd4(obj, &p);
            }
            break;
        case 19:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0203a5f8(obj, &p);
            }
            break;
        case 20:
            obj = func_020468a0(0x94, 1, 4);
            if (obj != 0) {
                obj = func_02039680(obj, &p);
            }
            break;
        case 21:
            obj = func_020468a0(0x38, 1, 4);
            if (obj != 0) {
                obj = func_0202c360(obj, &p);
            }
            break;
        case 22:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202e330(obj, &p);
            }
            break;
        case 23:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02027cdc(obj, &p);
            }
            break;
        case 24:
            obj = func_020468a0(0x48, 1, 4);
            if (obj != 0) {
                obj = func_02028220(obj, &p);
            }
            break;
        case 25:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202cb44(obj, &p);
            }
            break;
        case 26:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202c664(obj, &p);
            }
            break;
        case 27:
            obj = func_020468a0(0xA4, 1, 4);
            if (obj != 0) {
                obj = func_0201c774(obj, &p);
            }
            break;
        case 28:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202bdcc(obj, &p);
            }
            break;
        case 29:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02028878(obj, &p);
            }
            break;
        case 30:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02019608(obj, &p);
            }
            break;
        case 31:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202c134(obj, &p);
            }
            break;
        case 32:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02038a20(obj, &p);
            }
            break;
        case 33:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02027694(obj, &p);
            }
            break;
        case 34:
            obj = func_020468a0(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0201d4a4(obj, &p);
            }
            break;
        case 35:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0201d7a4(obj, &p);
            }
            break;
        case 36:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202e608(obj, &p);
            }
            break;
        case 37:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202efe0(obj, &p);
            }
            break;
        case 38:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02026bc0(obj, &p);
            }
            break;
        case 39:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202cec0(obj, &p);
            }
            break;
        case 40:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_020303d0(obj, &p);
            }
            break;
        case 41:
            obj = func_020468a0(0x40, 1, 4);
            if (obj != 0) {
                obj = func_020270f8(obj, &p);
            }
            break;
        case 42:
            obj = func_020468a0(0x48, 1, 4);
            if (obj != 0) {
                obj = func_02025134(obj, &p);
            }
            break;
        case 43:
            obj = func_020468a0(0x58, 1, 4);
            if (obj != 0) {
                obj = func_02025a7c(obj, &p);
            }
            break;
        case 44:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0202fc78(obj, &p);
            }
            break;
        case 45:
            obj = func_020468a0(0x40, 1, 4);
            if (obj != 0) {
                obj = func_020286b8(obj, &p);
            }
            break;
        case 46:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202d9bc(obj, &p);
            }
            break;
        case 47:
            obj = func_020468a0(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_0202490c(obj, &p);
            }
            break;
        case 49:
            obj = func_020468a0(0xA0, 1, 4);
            if (obj != 0) {
                obj = func_02029ad0(obj, &p);
            }
            break;
        case 50:
            obj = func_020468a0(0x54, 1, 4);
            if (obj != 0) {
                obj = func_02036458(obj, &p);
            }
            break;
        case 51:
            obj = func_020468a0(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_02037970(obj, &p);
            }
            break;
        case 52:
            obj = func_020468a0(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02028c30(obj, &p);
            }
            break;
        case 53:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202f5f4(obj, &p);
            }
            break;
        case 54:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0201cba8(obj, &p);
            }
            break;
        case 55:
            obj = func_020468a0(0x50, 1, 4);
            if (obj != 0) {
                obj = func_020274c4(obj, &p);
            }
            break;
        case 56:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02031b6c(obj, &p);
            }
            break;
        case 57:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202b6fc(obj, &p);
            }
            break;
        case 58:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202b43c(obj, &p);
            }
            break;
        case 59:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02030094(obj, &p);
            }
            break;
        case 60:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202ba7c(obj, &p);
            }
            break;
        case 61:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02034f00(obj, &p);
            }
            break;
        case 62:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02028424(obj, &p);
            }
            break;
        case 63:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02036bc0(obj, &p);
            }
            break;
        case 65:
            obj = func_020468a0(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02031474(obj, &p);
            }
            break;
        case 67:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202e070(obj, &p);
            }
            break;
        case 64:
            obj = func_020468a0(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02030cc8(obj, &p);
            }
            break;
        case 66:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02030214(obj, &p);
            }
            break;
        case 68:
            obj = func_020468a0(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202d240(obj, &p);
            }
            break;
        case 69:
            obj = func_020468a0(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0202ad78(obj, &p);
            }
            break;
        case 48:
            obj = func_020468a0(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02028a4c(obj, &p);
            }
            break;
        case 70:
            obj = func_020468a0(0x48, 1, 4);
            if (obj != 0) {
                obj = func_0201dc30(obj, &p);
            }
            break;
        case 71:
            obj = func_020468a0(0x58, 1, 4);
            if (obj != 0) {
                obj = func_0201e164(obj, &p);
            }
            break;
        case 72:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0203166c(obj, &p);
            }
            break;
        case 73:
            obj = func_020468a0(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202632c(obj, &p);
            }
            break;
        case 74:
            obj = func_020468a0(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_020278ac(obj, &p);
            }
            break;
        case 75:
            obj = func_020468a0(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_020261bc(obj, &p);
            }
            break;
        case 0:
        default:
            break;
    }
    return obj;
}
