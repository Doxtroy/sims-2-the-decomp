/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Params {
    s32 unk_00;
    s32 unk_04;
    void *unk_08;
    s32 unk_0C;
} Params;

void *func_02019100(void *, Params *);
void *func_02019420(void *, Params *);
void *func_02019618(void *, Params *);
void *func_02019784(void *, Params *);
void *func_02019c1c(void *, Params *);
void *func_0201a434(void *, Params *);
void *func_0201af88(void *, Params *);
void *func_0201c714(void *, Params *);
void *func_0201cb48(void *, Params *);
void *func_0201cf8c(void *, Params *);
void *func_0201d444(void *, Params *);
void *func_0201d744(void *, Params *);
void *func_0201dbd0(void *, Params *);
void *func_0201e104(void *, Params *);
void *func_0201e2e0(void *, Params *);
void *func_02021044(void *, Params *);
void *func_0202484c(void *, Params *);
void *func_02025074(void *, Params *);
void *func_020259bc(void *, Params *);
void *func_020260fc(void *, Params *);
void *func_0202626c(void *, Params *);
void *func_02026828(void *, Params *, s32);
void *func_02026b00(void *, Params *);
void *func_02026d8c(void *, Params *);
void *func_02027040(void *, Params *);
void *func_02027200(void *, Params *);
void *func_0202740c(void *, Params *);
void *func_020275dc(void *, Params *);
void *func_020277f4(void *, Params *);
void *func_02027c24(void *, Params *);
void *func_02028168(void *, Params *);
void *func_02028374(void *, Params *);
void *func_02028608(void *, Params *);
void *func_020287c8(void *, Params *);
void *func_0202899c(void *, Params *);
void *func_02028b80(void *, Params *);
void *func_02029290(void *, Params *);
void *func_02029a1c(void *, Params *);
void *func_0202a720(void *, Params *);
void *func_0202acc4(void *, Params *);
void *func_0202b388(void *, Params *);
void *func_0202b648(void *, Params *);
void *func_0202b9c8(void *, Params *);
void *func_0202bd18(void *, Params *);
void *func_0202c080(void *, Params *);
void *func_0202c2ac(void *, Params *);
void *func_0202c5b0(void *, Params *);
void *func_0202ca90(void *, Params *);
void *func_0202ce0c(void *, Params *);
void *func_0202d18c(void *, Params *);
void *func_0202d908(void *, Params *);
void *func_0202dfbc(void *, Params *);
void *func_0202e27c(void *, Params *);
void *func_0202e554(void *, Params *);
void *func_0202ef2c(void *, Params *);
void *func_0202f540(void *, Params *);
void *func_0202fbc4(void *, Params *);
void *func_0202ffe0(void *, Params *);
void *func_02030160(void *, Params *);
void *func_02030324(void *, Params *);
void *func_02030c1c(void *, Params *);
void *func_020313c8(void *, Params *);
void *func_020315c0(void *, Params *);
void *func_02031ac0(void *, Params *);
void *func_02034978(void *, Params *);
void *func_02034e54(void *, Params *);
void *func_020363ac(void *, Params *);
void *func_02036b14(void *, Params *);
void *func_020378c4(void *, Params *);
void *func_02038310(void *, Params *);
void *func_02038974(void *, Params *);
void *func_020395d4(void *, Params *);
void *func_02039c28(void *, Params *);
void *func_0203a54c(void *, Params *);
void *func_02046814(s32, s32, s32);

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
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02019420(obj, &p);
            }
            break;
        case 3:
            obj = func_02046814(0x54, 1, 4);
            if (obj != 0) {
                obj = func_0201cf8c(obj, &p);
            }
            break;
        case 4:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02019784(obj, &p);
            }
            break;
        case 5:
            obj = func_02046814(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0201e2e0(obj, &p);
            }
            break;
        case 12:
            obj = func_02046814(0x50, 1, 4);
            if (obj != 0) {
                obj = func_02021044(obj, &p);
            }
            break;
        case 6:
            obj = func_02046814(0x54, 1, 4);
            if (obj != 0) {
                obj = func_0201a434(obj, &p);
            }
            break;
        case 2:
            obj = func_02046814(0x44, 1, 4);
            if (obj != 0) {
                obj = func_02019100(obj, &p);
            }
            break;
        case 7:
            obj = func_02046814(0x84, 1, 4);
            if (obj != 0) {
                obj = func_02034978(obj, &p);
            }
            break;
        case 8:
            obj = func_02046814(0x60, 1, 4);
            if (obj != 0) {
                obj = func_02026828(obj, &p, 0);
            }
            break;
        case 9:
            obj = func_02046814(0x60, 1, 4);
            if (obj != 0) {
                obj = func_02026828(obj, &p, 1);
            }
            break;
        case 13:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02027200(obj, &p);
            }
            break;
        case 10:
            obj = func_02046814(0x64, 1, 4);
            if (obj != 0) {
                obj = func_0201af88(obj, &p);
            }
            break;
        case 11:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02026d8c(obj, &p);
            }
            break;
        case 14:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02029290(obj, &p);
            }
            break;
        case 15:
            obj = func_02046814(0x50, 1, 4);
            if (obj != 0) {
                obj = func_0202a720(obj, &p);
            }
            break;
        case 16:
            obj = func_02046814(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_02019c1c(obj, &p);
            }
            break;
        case 17:
            obj = func_02046814(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02038310(obj, &p);
            }
            break;
        case 18:
            obj = func_02046814(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02039c28(obj, &p);
            }
            break;
        case 19:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0203a54c(obj, &p);
            }
            break;
        case 20:
            obj = func_02046814(0x94, 1, 4);
            if (obj != 0) {
                obj = func_020395d4(obj, &p);
            }
            break;
        case 21:
            obj = func_02046814(0x38, 1, 4);
            if (obj != 0) {
                obj = func_0202c2ac(obj, &p);
            }
            break;
        case 22:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202e27c(obj, &p);
            }
            break;
        case 23:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_02027c24(obj, &p);
            }
            break;
        case 24:
            obj = func_02046814(0x48, 1, 4);
            if (obj != 0) {
                obj = func_02028168(obj, &p);
            }
            break;
        case 25:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202ca90(obj, &p);
            }
            break;
        case 26:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202c5b0(obj, &p);
            }
            break;
        case 27:
            obj = func_02046814(0xA4, 1, 4);
            if (obj != 0) {
                obj = func_0201c714(obj, &p);
            }
            break;
        case 28:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202bd18(obj, &p);
            }
            break;
        case 29:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_020287c8(obj, &p);
            }
            break;
        case 30:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02019618(obj, &p);
            }
            break;
        case 31:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202c080(obj, &p);
            }
            break;
        case 32:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02038974(obj, &p);
            }
            break;
        case 33:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_020275dc(obj, &p);
            }
            break;
        case 34:
            obj = func_02046814(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0201d444(obj, &p);
            }
            break;
        case 35:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0201d744(obj, &p);
            }
            break;
        case 36:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202e554(obj, &p);
            }
            break;
        case 37:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202ef2c(obj, &p);
            }
            break;
        case 38:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02026b00(obj, &p);
            }
            break;
        case 39:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202ce0c(obj, &p);
            }
            break;
        case 40:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02030324(obj, &p);
            }
            break;
        case 41:
            obj = func_02046814(0x40, 1, 4);
            if (obj != 0) {
                obj = func_02027040(obj, &p);
            }
            break;
        case 42:
            obj = func_02046814(0x48, 1, 4);
            if (obj != 0) {
                obj = func_02025074(obj, &p);
            }
            break;
        case 43:
            obj = func_02046814(0x58, 1, 4);
            if (obj != 0) {
                obj = func_020259bc(obj, &p);
            }
            break;
        case 44:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0202fbc4(obj, &p);
            }
            break;
        case 45:
            obj = func_02046814(0x40, 1, 4);
            if (obj != 0) {
                obj = func_02028608(obj, &p);
            }
            break;
        case 46:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202d908(obj, &p);
            }
            break;
        case 47:
            obj = func_02046814(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_0202484c(obj, &p);
            }
            break;
        case 49:
            obj = func_02046814(0xA0, 1, 4);
            if (obj != 0) {
                obj = func_02029a1c(obj, &p);
            }
            break;
        case 50:
            obj = func_02046814(0x54, 1, 4);
            if (obj != 0) {
                obj = func_020363ac(obj, &p);
            }
            break;
        case 51:
            obj = func_02046814(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_020378c4(obj, &p);
            }
            break;
        case 52:
            obj = func_02046814(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02028b80(obj, &p);
            }
            break;
        case 53:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202f540(obj, &p);
            }
            break;
        case 54:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_0201cb48(obj, &p);
            }
            break;
        case 55:
            obj = func_02046814(0x50, 1, 4);
            if (obj != 0) {
                obj = func_0202740c(obj, &p);
            }
            break;
        case 56:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02031ac0(obj, &p);
            }
            break;
        case 57:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202b648(obj, &p);
            }
            break;
        case 58:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202b388(obj, &p);
            }
            break;
        case 59:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202ffe0(obj, &p);
            }
            break;
        case 60:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_0202b9c8(obj, &p);
            }
            break;
        case 61:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_02034e54(obj, &p);
            }
            break;
        case 62:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02028374(obj, &p);
            }
            break;
        case 63:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_02036b14(obj, &p);
            }
            break;
        case 65:
            obj = func_02046814(0x34, 1, 4);
            if (obj != 0) {
                obj = func_020313c8(obj, &p);
            }
            break;
        case 67:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202dfbc(obj, &p);
            }
            break;
        case 64:
            obj = func_02046814(0x38, 1, 4);
            if (obj != 0) {
                obj = func_02030c1c(obj, &p);
            }
            break;
        case 66:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_02030160(obj, &p);
            }
            break;
        case 68:
            obj = func_02046814(0x30, 1, 4);
            if (obj != 0) {
                obj = func_0202d18c(obj, &p);
            }
            break;
        case 69:
            obj = func_02046814(0x3C, 1, 4);
            if (obj != 0) {
                obj = func_0202acc4(obj, &p);
            }
            break;
        case 48:
            obj = func_02046814(0x38, 1, 4);
            if (obj != 0) {
                obj = func_0202899c(obj, &p);
            }
            break;
        case 70:
            obj = func_02046814(0x48, 1, 4);
            if (obj != 0) {
                obj = func_0201dbd0(obj, &p);
            }
            break;
        case 71:
            obj = func_02046814(0x58, 1, 4);
            if (obj != 0) {
                obj = func_0201e104(obj, &p);
            }
            break;
        case 72:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_020315c0(obj, &p);
            }
            break;
        case 73:
            obj = func_02046814(0x28, 1, 4);
            if (obj != 0) {
                obj = func_0202626c(obj, &p);
            }
            break;
        case 74:
            obj = func_02046814(0x2C, 1, 4);
            if (obj != 0) {
                obj = func_020277f4(obj, &p);
            }
            break;
        case 75:
            obj = func_02046814(0x4C, 1, 4);
            if (obj != 0) {
                obj = func_020260fc(obj, &p);
            }
            break;
        case 0:
        default:
            break;
    }
    return obj;
}
