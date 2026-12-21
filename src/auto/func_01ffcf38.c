/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef s32 BOOL;
typedef s32 fx32;
typedef struct {
    fx32 x, y, z;
} VecFx32;
typedef struct {
    fx32 _00, _01, _02, _10, _11, _12, _20, _21, _22;
} MtxFx33;
typedef struct NNSG3dResDict {
    u8 revision;
    u8 numEntry;
    u16 sizeDictBlk;
    u16 unk_04;
    u16 ofsEntry;
} NNSG3dResDict;
typedef struct NNSG3dJntAnmResult {
    u32 flag;
    VecFx32 scale;
    VecFx32 scaleEx0;
    VecFx32 scaleEx1;
    MtxFx33 rot;
    VecFx32 trans;
} NNSG3dJntAnmResult;
typedef struct NNSG3dRS NNSG3dRS;
typedef void (*SbcCallback)(NNSG3dRS *rs);
typedef BOOL (*BlendFunc)(void *result, void *obj, u32 idx);
typedef struct NNSG3dRenderObj {
    u32 flag;
    void *resMdl;
    void *anmMat;
    BlendFunc funcBlendMat;
    void *anmJnt;
    BlendFunc funcBlendJnt;
    void *anmVis;
    BlendFunc funcBlendVis;
    SbcCallback cbFunc;
    u8 cbCmd;
    u8 cbTiming;
    u16 unk_26;
    SbcCallback cbInitFunc;
    void *unk_2c;
    u8 *ptrUserSbc;
    NNSG3dJntAnmResult *recJntAnm;
} NNSG3dRenderObj;
typedef void (*JntScaleFunc)(NNSG3dJntAnmResult *r, const void *p, const u8 *cmd, u32 flag);
typedef void (*JntMtxFunc)(NNSG3dJntAnmResult *r);
struct NNSG3dRS {
    u8 *c;
    NNSG3dRenderObj *pRenderObj;
    u32 flag;
    SbcCallback cbVecFunc[32];
    u8 cbVecTiming[32];
    u8 currentNode;
    u8 currentMat;
    u8 currentNodeDesc;
    u8 unk_af;
    void *pMatAnmResult;
    NNSG3dJntAnmResult *pJntAnmResult;
    void *pVisAnmResult;
    u32 isMatCached[4];
    u32 isScaleCacheOne[2];
    NNSG3dResDict *pResNodeInfo;
    void *pResMat;
    void *pResShp;
    fx32 posScale;
    fx32 invPosScale;
    JntScaleFunc funcJntScale;
    JntMtxFunc funcJntMtx;
    void *funcTexMtx;
    u8 tmpMatAnmResult[0x38];
    NNSG3dJntAnmResult tmpJntAnmResult;
};

extern void func_020f09a0(u32 op, const u32 *args, u32 num);
extern void func_020fcda0(void *p);
extern u8 data_0212b318[][4];

void func_01ffcf38(NNSG3dRS *rs, u32 opt) {
    u32 cmdLen  = 4;
    u32 idxNode = rs->c[1];
    u32 cbTiming;
    BOOL cbSkip;

    rs->currentNodeDesc = idxNode;
    rs->flag |= 0x10;
    if (rs->flag & 0x400) {
        if (opt == 0x40 || opt == 0x60) {
            cmdLen++;
        }
        if (opt == 0x20 || opt == 0x60) {
            cmdLen++;
            if (!(rs->flag & 0x100)) {
                u32 arg = rs->c[4];
                func_020f09a0(0x14, &arg, 1);
            }
        }
        rs->c += cmdLen;
        return;
    }
    if (opt == 0x40 || opt == 0x60) {
        u32 arg;
        if (opt == 0x40) {
            arg = rs->c[4];
        } else {
            arg = rs->c[5];
        }
        cmdLen++;
        if (!(rs->flag & 0x100)) {
            func_020f09a0(0x14, &arg, 1);
        }
    }
    rs->pJntAnmResult = &rs->tmpJntAnmResult;
    cbTiming          = (rs->cbVecFunc[6] != NULL) ? rs->cbVecTiming[6] : 0;
    if (cbTiming == 1) {
        rs->flag &= ~0x40;
        rs->cbVecFunc[6](rs);
        cbTiming = (rs->cbVecFunc[6] != NULL) ? rs->cbVecTiming[6] : 0;
        cbSkip   = rs->flag & 0x40;
    } else {
        cbSkip = 0;
    }
    if (!cbSkip) {
        NNSG3dJntAnmResult *result;
        BOOL noCalc;
        NNSG3dRenderObj *obj = rs->pRenderObj;
        if (obj->recJntAnm != NULL) {
            result = &obj->recJntAnm[idxNode];
            noCalc = !(rs->flag & 0x80);
        } else {
            result = &rs->tmpJntAnmResult;
            noCalc = 0;
        }
        if (!noCalc) {
            result->flag = 0;
            obj          = rs->pRenderObj;
            if (obj->anmJnt == NULL || !obj->funcBlendJnt(result, obj->anmJnt, idxNode)) {
                NNSG3dResDict *dict = rs->pResNodeInfo;
                u8 *entry           = (u8 *) dict + dict->ofsEntry;
                s32 flag;
                const u8 *p;
                const u8 *nd = (u8 *) dict + *(u32 *) (entry + 4 + *(u16 *) entry * idxNode);
                p            = nd + 4;
                if (*(u16 *) nd & 1) {
                    result->flag |= 4;
                } else {
                    result->trans.x = ((const fx32 *) p)[0];
                    result->trans.y = ((const fx32 *) p)[1];
                    result->trans.z = ((const fx32 *) p)[2];
                    p += 12;
                }
                flag = *(u16 *) nd;
                if (flag & 2) {
                    result->flag |= 2;
                } else if (flag & 8) {
                    s32 idxPivot = (flag & 0xf0) >> 4;
                    fx32 A       = ((const s16 *) p)[0];
                    fx32 B       = ((const s16 *) p)[1];
                    func_020fcda0(&result->rot);
                    p += 4;
                    (&result->rot._00)[idxPivot]                   = (*(u16 *) nd & 0x100) ? -0x1000 : 0x1000;
                    (&result->rot._00)[data_0212b318[idxPivot][0]] = A;
                    (&result->rot._00)[data_0212b318[idxPivot][1]] = B;
                    if (*(u16 *) nd & 0x200) {
                        B = -B;
                    }
                    (&result->rot._00)[data_0212b318[idxPivot][2]] = B;
                    if (*(u16 *) nd & 0x400) {
                        A = -A;
                    }
                    (&result->rot._00)[data_0212b318[idxPivot][3]] = A;
                } else {
                    result->rot._00 = ((const s16 *) nd)[1];
                    result->rot._01 = ((const s16 *) p)[0];
                    result->rot._02 = ((const s16 *) p)[1];
                    result->rot._10 = ((const s16 *) p)[2];
                    result->rot._11 = ((const s16 *) p)[3];
                    result->rot._12 = ((const s16 *) p)[4];
                    result->rot._20 = ((const s16 *) p)[5];
                    result->rot._21 = ((const s16 *) p)[6];
                    result->rot._22 = ((const s16 *) p)[7];
                    p += 16;
                }
                rs->funcJntScale(result, p, rs->c, *(u16 *) nd);
            }
        }
        rs->pJntAnmResult = result;
    }
    if (cbTiming == 2) {
        rs->flag &= ~0x40;
        rs->cbVecFunc[6](rs);
        cbTiming = (rs->cbVecFunc[6] != NULL) ? rs->cbVecTiming[6] : 0;
        cbSkip   = rs->flag & 0x40;
    } else {
        cbSkip = 0;
    }
    if (!cbSkip && !(rs->flag & 0x100)) {
        rs->funcJntMtx(rs->pJntAnmResult);
    }
    rs->pJntAnmResult = NULL;
    if (cbTiming == 3) {
        rs->flag &= ~0x40;
        rs->cbVecFunc[6](rs);
        cbTiming = (rs->cbVecFunc[6] != NULL) ? rs->cbVecTiming[6] : 0;
        cbSkip   = rs->flag & 0x40;
    } else {
        cbSkip = 0;
    }
    if (opt == 0x20 || opt == 0x60) {
        cmdLen++;
        if (!cbSkip && !(rs->flag & 0x100)) {
            u32 arg = rs->c[4];
            func_020f09a0(0x13, &arg, 1);
        }
    }
    rs->c += cmdLen;
}
