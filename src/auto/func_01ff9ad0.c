/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func01FF9AD0Params {
    s32 unk_00;
    s32 unk_04;
    void *unk_08;
    s32 unk_0C;
} Func01FF9AD0Params;

typedef struct Func01FF9AD0Obj {
    u8 unk_00[0x4C];
    s32 unk_4C;
} Func01FF9AD0Obj;

void *func_02019100(void *, Func01FF9AD0Params *);
void *func_02019420(void *, Func01FF9AD0Params *);
void *func_02019618(void *, Func01FF9AD0Params *);
void *func_02019784(void *, Func01FF9AD0Params *);
void *func_02019c1c(void *, Func01FF9AD0Params *);
void *func_0201a434(void *, Func01FF9AD0Params *);
void *func_0201af88(void *, Func01FF9AD0Params *);
void *func_0201c78c(void *, Func01FF9AD0Params *);
void *func_0201cbc0(void *, Func01FF9AD0Params *);
void *func_0201d004(void *, Func01FF9AD0Params *);
void *func_0201d4bc(void *, Func01FF9AD0Params *);
void *func_0201d7bc(void *, Func01FF9AD0Params *);
void *func_0201dc48(void *, Func01FF9AD0Params *);
void *func_0201e17c(void *, Func01FF9AD0Params *);
void *func_0201e358(void *, Func01FF9AD0Params *);
void *func_020210bc(void *, Func01FF9AD0Params *);
void *func_020248c4(void *, Func01FF9AD0Params *);
void *func_020250ec(void *, Func01FF9AD0Params *);
void *func_02025a34(void *, Func01FF9AD0Params *);
void *func_02026174(void *, Func01FF9AD0Params *);
void *func_020262e4(void *, Func01FF9AD0Params *);
void *func_020268a0(void *, Func01FF9AD0Params *, s32);
void *func_02026b78(void *, Func01FF9AD0Params *);
void *func_02026e04(void *, Func01FF9AD0Params *);
void *func_020270b8(void *, Func01FF9AD0Params *);
void *func_02027278(void *, Func01FF9AD0Params *);
void *func_02027484(void *, Func01FF9AD0Params *);
void *func_02027654(void *, Func01FF9AD0Params *);
void *func_0202786c(void *, Func01FF9AD0Params *);
void *func_02027c9c(void *, Func01FF9AD0Params *);
void *func_020281e0(void *, Func01FF9AD0Params *);
void *func_020283ec(void *, Func01FF9AD0Params *);
void *func_02028680(void *, Func01FF9AD0Params *);
void *func_02028840(void *, Func01FF9AD0Params *);
void *func_02028a14(void *, Func01FF9AD0Params *);
void *func_02028bf8(void *, Func01FF9AD0Params *);
void *func_02029308(void *, Func01FF9AD0Params *);
void *func_02029a94(void *, Func01FF9AD0Params *);
void *func_0202a798(void *, Func01FF9AD0Params *);
void *func_0202ad3c(void *, Func01FF9AD0Params *);
void *func_0202b400(void *, Func01FF9AD0Params *);
void *func_0202b6c0(void *, Func01FF9AD0Params *);
void *func_0202ba40(void *, Func01FF9AD0Params *);
void *func_0202bd90(void *, Func01FF9AD0Params *);
void *func_0202c0f8(void *, Func01FF9AD0Params *);
void *func_0202c324(void *, Func01FF9AD0Params *);
void *func_0202c628(void *, Func01FF9AD0Params *);
void *func_0202cb08(void *, Func01FF9AD0Params *);
void *func_0202ce84(void *, Func01FF9AD0Params *);
void *func_0202d204(void *, Func01FF9AD0Params *);
void *func_0202d980(void *, Func01FF9AD0Params *);
void *func_0202e034(void *, Func01FF9AD0Params *);
void *func_0202e2f4(void *, Func01FF9AD0Params *);
void *func_0202e5cc(void *, Func01FF9AD0Params *);
void *func_0202efa4(void *, Func01FF9AD0Params *);
void *func_0202f5b8(void *, Func01FF9AD0Params *);
void *func_0202fc3c(void *, Func01FF9AD0Params *);
void *func_02030058(void *, Func01FF9AD0Params *);
void *func_020301d8(void *, Func01FF9AD0Params *);
void *func_0203039c(void *, Func01FF9AD0Params *);
void *func_02030c94(void *, Func01FF9AD0Params *);
void *func_02031440(void *, Func01FF9AD0Params *);
void *func_02031638(void *, Func01FF9AD0Params *);
void *func_02031b38(void *, Func01FF9AD0Params *);
void *func_020349f0(void *, Func01FF9AD0Params *);
void *func_02034ecc(void *, Func01FF9AD0Params *);
void *func_02036424(void *, Func01FF9AD0Params *);
void *func_02036b8c(void *, Func01FF9AD0Params *);
void *func_0203793c(void *, Func01FF9AD0Params *);
void *func_02038388(void *, Func01FF9AD0Params *);
void *func_020389ec(void *, Func01FF9AD0Params *);
void *func_0203964c(void *, Func01FF9AD0Params *);
void *func_02039ca0(void *, Func01FF9AD0Params *);
void *func_0203a5c4(void *, Func01FF9AD0Params *);
void *func_0204688c(s32, s32, s32);

void *func_01ff9ad0(void *arg0, u32 arg1, s32 arg2, s32 arg3) {
    Func01FF9AD0Params p;
    void *obj;

    p.unk_08 = arg0;
    p.unk_00 = ((Func01FF9AD0Obj *) arg0)->unk_4C;
    p.unk_04 = arg2;
    p.unk_0C = arg3;
    obj      = 0;
    switch (arg1) {
        case 1:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02019420(obj, &p);
            }
            break;
        case 3:
            obj = func_0204688c(0x54, 1, 4);
            if (obj != 0) {
                obj = func_0201d004(obj, &p);
            }
            break;
        case 4:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02019784(obj, &p);
            }
            break;
        case 5:
            obj = func_0204688c(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0201e358(obj, &p);
            }
            break;
        case 12:
            obj = func_0204688c(0x50, 1, 4);
            if (obj != 0) {
                obj = func_020210bc(obj, &p);
            }
            break;
        case 6:
            obj = func_0204688c(0x54, 1, 4);
            if (obj != 0) {
                obj = func_0201a434(obj, &p);
            }
            break;
        case 2:
            obj = func_0204688c(0x44, 1, 4);
            if (obj != 0) {
                obj = func_02019100(obj, &p);
            }
            break;
        case 7:
            obj = func_0204688c(0x84, 1, 4);
            if (obj != 0) {
                obj = func_020349f0(obj, &p);
            }
            break;
        case 8:
            obj = func_0204688c(0x60, 1, 4);
            if (obj != 0) {
                obj = func_020268a0(obj, &p, 0);
            }
            break;
        case 9:
            obj = func_0204688c(0x60, 1, 4);
            if (obj != 0) {
                obj = func_020268a0(obj, &p, 1);
            }
            break;
        case 13:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02027278(obj, &p);
            }
            break;
        case 10:
            obj = func_0204688c(0x64, 1, 4);
            if (obj != 0) {
                obj = func_0201af88(obj, &p);
            }
            break;
        case 11:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02026e04(obj, &p);
            }
            break;
        case 14:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02029308(obj, &p);
            }
            break;
        case 15:
            obj = func_0204688c(0x50, 1, 4);
            if (obj != 0) {
                obj = func_0202a798(obj, &p);
            }
            break;
        case 16:
            obj = func_0204688c(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_02019c1c(obj, &p);
            }
            break;
        case 17:
            obj = func_0204688c(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02038388(obj, &p);
            }
            break;
        case 18:
            obj = func_0204688c(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02039ca0(obj, &p);
            }
            break;
        case 19:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0203a5c4(obj, &p);
            }
            break;
        case 20:
            obj = func_0204688c(0x94, 1, 4);
            if (obj != 0) {
                obj = func_0203964c(obj, &p);
            }
            break;
        case 21:
            obj = func_0204688c(0x38, 1, 4);
            if (obj != 0) {
                obj = func_0202c324(obj, &p);
            }
            break;
        case 22:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202e2f4(obj, &p);
            }
            break;
        case 23:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02027c9c(obj, &p);
            }
            break;
        case 24:
            obj = func_0204688c(0x48, 1, 4);
            if (obj != 0) {
                obj = func_020281e0(obj, &p);
            }
            break;
        case 25:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202cb08(obj, &p);
            }
            break;
        case 26:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202c628(obj, &p);
            }
            break;
        case 27:
            obj = func_0204688c(0xA4, 1, 4);
            if (obj != 0) {
                obj = func_0201c78c(obj, &p);
            }
            break;
        case 28:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202bd90(obj, &p);
            }
            break;
        case 29:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02028840(obj, &p);
            }
            break;
        case 30:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02019618(obj, &p);
            }
            break;
        case 31:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202c0f8(obj, &p);
            }
            break;
        case 32:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_020389ec(obj, &p);
            }
            break;
        case 33:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02027654(obj, &p);
            }
            break;
        case 34:
            obj = func_0204688c(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0201d4bc(obj, &p);
            }
            break;
        case 35:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0201d7bc(obj, &p);
            }
            break;
        case 36:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202e5cc(obj, &p);
            }
            break;
        case 37:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202efa4(obj, &p);
            }
            break;
        case 38:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02026b78(obj, &p);
            }
            break;
        case 39:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202ce84(obj, &p);
            }
            break;
        case 40:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0203039c(obj, &p);
            }
            break;
        case 41:
            obj = func_0204688c(0x40, 1, 4);
            if (obj != 0) {
                obj = func_020270b8(obj, &p);
            }
            break;
        case 42:
            obj = func_0204688c(0x48, 1, 4);
            if (obj != 0) {
                obj = func_020250ec(obj, &p);
            }
            break;
        case 43:
            obj = func_0204688c(0x58, 1, 4);
            if (obj != 0) {
                obj = func_02025a34(obj, &p);
            }
            break;
        case 44:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0202fc3c(obj, &p);
            }
            break;
        case 45:
            obj = func_0204688c(0x40, 1, 4);
            if (obj != 0) {
                obj = func_02028680(obj, &p);
            }
            break;
        case 46:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202d980(obj, &p);
            }
            break;
        case 47:
            obj = func_0204688c(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_020248c4(obj, &p);
            }
            break;
        case 49:
            obj = func_0204688c(0xA0, 1, 4);
            if (obj != 0) {
                obj = func_02029a94(obj, &p);
            }
            break;
        case 50:
            obj = func_0204688c(0x54, 1, 4);
            if (obj != 0) {
                obj = func_02036424(obj, &p);
            }
            break;
        case 51:
            obj = func_0204688c(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0203793c(obj, &p);
            }
            break;
        case 52:
            obj = func_0204688c(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02028bf8(obj, &p);
            }
            break;
        case 53:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202f5b8(obj, &p);
            }
            break;
        case 54:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0201cbc0(obj, &p);
            }
            break;
        case 55:
            obj = func_0204688c(0x50, 1, 4);
            if (obj != 0) {
                obj = func_02027484(obj, &p);
            }
            break;
        case 56:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02031b38(obj, &p);
            }
            break;
        case 57:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202b6c0(obj, &p);
            }
            break;
        case 58:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202b400(obj, &p);
            }
            break;
        case 59:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02030058(obj, &p);
            }
            break;
        case 60:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202ba40(obj, &p);
            }
            break;
        case 61:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02034ecc(obj, &p);
            }
            break;
        case 62:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_020283ec(obj, &p);
            }
            break;
        case 63:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02036b8c(obj, &p);
            }
            break;
        case 65:
            obj = func_0204688c(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02031440(obj, &p);
            }
            break;
        case 67:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202e034(obj, &p);
            }
            break;
        case 64:
            obj = func_0204688c(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02030c94(obj, &p);
            }
            break;
        case 66:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_020301d8(obj, &p);
            }
            break;
        case 68:
            obj = func_0204688c(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202d204(obj, &p);
            }
            break;
        case 69:
            obj = func_0204688c(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0202ad3c(obj, &p);
            }
            break;
        case 48:
            obj = func_0204688c(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02028a14(obj, &p);
            }
            break;
        case 70:
            obj = func_0204688c(0x48, 1, 4);
            if (obj != 0) {
                obj = func_0201dc48(obj, &p);
            }
            break;
        case 71:
            obj = func_0204688c(0x58, 1, 4);
            if (obj != 0) {
                obj = func_0201e17c(obj, &p);
            }
            break;
        case 72:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02031638(obj, &p);
            }
            break;
        case 73:
            obj = func_0204688c(0x28, 1, 4);
            if (obj != 0) {
                obj = func_020262e4(obj, &p);
            }
            break;
        case 74:
            obj = func_0204688c(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202786c(obj, &p);
            }
            break;
        case 75:
            obj = func_0204688c(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_02026174(obj, &p);
            }
            break;
        case 0:
        default:
            break;
    }
    return obj;
}
