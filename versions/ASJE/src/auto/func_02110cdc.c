/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

typedef void (*DtorFn)(void *, int);
typedef void (*FreeFn)(void *);
typedef void (*Free2Fn)(void *, int);

typedef struct ExceptionInfo {
    char *current_function;
    u8 *exception_record;
    u8 *action_pointer;
} ExceptionInfo;

typedef struct CatchInfo {
    void *location;
    void *typeinfo;
    DtorFn dtor;
} CatchInfo;

typedef struct ThrowContext {
    char *throwtype;
    void *location;
    DtorFn dtor;
    CatchInfo *catchinfo;
    char *returnaddr;
    char *sp;
    char *fp;
    s32 regs[16];
} ThrowContext;

extern int func_02110484(ThrowContext *context, ExceptionInfo *info);
extern void func_0211191c(int retaddr, ExceptionInfo *info);
extern void _ZSt9terminatev(void);
extern void func_021103dc(ThrowContext *context, ExceptionInfo *info);
extern u8 *_Z20__DecodeSignedNumberPcPl(u8 *p, s32 *out);
extern u8 *_Z22__DecodeUnsignedNumberPcPm(u8 *p, u32 *out);

static inline u32 Read32(u8 *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
}

void func_02110cdc(ThrowContext *context, ExceptionInfo *info, u8 *catcher) {
    u8 action;
    u8 *p;
    u8 *ip;

    for (;;) {
        ip = info->action_pointer;
        if (ip == 0) {
            func_0211191c(func_02110484(context, info), info);
            if (info->exception_record == 0) {
                _ZSt9terminatev();
            }
            func_021103dc(context, info);
            ip = info->action_pointer;
            if (ip == 0) {
                continue;
            }
        }
        action = *ip;
        switch (action & 0x1f) {
            case 1: {
                s32 offset;
                _Z20__DecodeSignedNumberPcPl(ip + 1, &offset);
                info->action_pointer += offset;
                break;
            }
            case 2: {
                s32 local;
                p = _Z20__DecodeSignedNumberPcPl(ip + 1, &local);
                ((DtorFn) (p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24)))(context->fp + local, -1);
                info->action_pointer = p + 4;
                break;
            }
            case 3: {
                s32 cond;
                s32 local;
                DtorFn dtor;
                int isreg = *ip & 0x40;
                u8 c;
                p    = _Z20__DecodeSignedNumberPcPl(ip + 1, &cond);
                p    = _Z20__DecodeSignedNumberPcPl(p, &local);
                dtor = (DtorFn) Read32(p);
                p += 4;
                if (isreg) {
                    c = context->regs[cond];
                } else {
                    c = *(u8 *) (context->fp + cond);
                }
                if (c) {
                    dtor(context->fp + local, -1);
                }
                info->action_pointer = p;
                break;
            }
            case 4: {
                s32 pointer;
                DtorFn dtor;
                int isreg = *ip & 0x20;
                char *obj;
                p    = _Z20__DecodeSignedNumberPcPl(ip + 1, &pointer);
                dtor = (DtorFn) Read32(p);
                p += 4;
                if (isreg) {
                    obj = (char *) context->regs[pointer];
                } else {
                    obj = *(char **) (context->fp + pointer);
                }
                dtor(obj, -1);
                info->action_pointer = p;
                break;
            }
            case 5: {
                s32 localarray;
                u32 elements;
                u32 size;
                DtorFn dtor;
                u32 n;
                char *ptr;
                p    = _Z20__DecodeSignedNumberPcPl(ip + 1, &localarray);
                p    = _Z22__DecodeUnsignedNumberPcPm(p, &elements);
                p    = _Z22__DecodeUnsignedNumberPcPm(p, &size);
                dtor = (DtorFn) Read32(p);
                p += 4;
                ptr = context->fp + localarray;
                ptr += elements * size;
                for (n = elements; n > 0; n--) {
                    ptr -= size;
                    dtor(ptr, -1);
                }
                info->action_pointer = p;
                break;
            }
            case 6: {
                s32 objectptr;
                s32 offset;
                DtorFn dtor;
                int isreg = *ip & 0x20;
                char *obj;
                p    = _Z20__DecodeSignedNumberPcPl(ip + 1, &objectptr);
                p    = _Z20__DecodeSignedNumberPcPl(p, &offset);
                dtor = (DtorFn) Read32(p);
                p += 4;
                if (isreg) {
                    obj = (char *) context->regs[objectptr];
                } else {
                    obj = *(char **) (context->fp + objectptr);
                }
                dtor(obj + offset, 0);
                info->action_pointer = p;
                break;
            }
            case 7: {
                s32 objectptr;
                s32 offset;
                DtorFn dtor;
                int isreg = *ip & 0x20;
                char *obj;
                p    = _Z20__DecodeSignedNumberPcPl(ip + 1, &objectptr);
                p    = _Z20__DecodeSignedNumberPcPl(p, &offset);
                dtor = (DtorFn) Read32(p);
                p += 4;
                if (isreg) {
                    obj = (char *) context->regs[objectptr];
                } else {
                    obj = *(char **) (context->fp + objectptr);
                }
                dtor(obj + offset, -1);
                info->action_pointer = p;
                break;
            }
            case 8: {
                s32 cond;
                s32 objectptr;
                s32 offset;
                DtorFn dtor;
                int isreg = *ip & 0x20;
                s16 c;
                char *obj;
                p    = _Z20__DecodeSignedNumberPcPl(ip + 1, &cond);
                p    = _Z20__DecodeSignedNumberPcPl(p, &objectptr);
                p    = _Z20__DecodeSignedNumberPcPl(p, &offset);
                dtor = (DtorFn) Read32(p);
                p += 4;
                if (action & 0x40) {
                    c = context->regs[cond];
                } else {
                    c = *(s16 *) (context->fp + cond);
                }
                if (c) {
                    if (isreg) {
                        obj = (char *) context->regs[objectptr];
                    } else {
                        obj = *(char **) (context->fp + objectptr);
                    }
                    dtor(obj + offset, -1);
                }
                info->action_pointer = p;
                break;
            }
            case 9: {
                s32 objectptr;
                s32 offset;
                u32 elements;
                u32 size;
                DtorFn dtor;
                int isreg = *ip & 0x20;
                u32 n;
                char *ptr;
                p    = _Z20__DecodeSignedNumberPcPl(ip + 1, &objectptr);
                p    = _Z20__DecodeSignedNumberPcPl(p, &offset);
                p    = _Z22__DecodeUnsignedNumberPcPm(p, &elements);
                p    = _Z22__DecodeUnsignedNumberPcPm(p, &size);
                dtor = (DtorFn) Read32(p);
                p += 4;
                if (isreg) {
                    ptr = (char *) context->regs[objectptr] + offset;
                } else {
                    ptr = *(char **) (context->fp + objectptr) + offset;
                }
                ptr += elements * size;
                for (n = elements; n > 0; n--) {
                    ptr -= size;
                    dtor(ptr, -1);
                }
                info->action_pointer = p;
                break;
            }
            case 10: {
                s32 pointer;
                FreeFn del;
                int isreg = *ip & 0x20;
                char *obj;
                p   = _Z20__DecodeSignedNumberPcPl(ip + 1, &pointer);
                del = (FreeFn) Read32(p);
                p += 4;
                if (isreg) {
                    obj = (char *) context->regs[pointer];
                } else {
                    obj = *(char **) (context->fp + pointer);
                }
                del(obj);
                info->action_pointer = p;
                break;
            }
            case 11: {
                s32 cond;
                s32 pointer;
                FreeFn del;
                int isreg = *ip & 0x20;
                u8 c;
                char *obj;
                p   = _Z20__DecodeSignedNumberPcPl(ip + 1, &cond);
                p   = _Z20__DecodeSignedNumberPcPl(p, &pointer);
                del = (FreeFn) Read32(p);
                p += 4;
                if (action & 0x40) {
                    c = context->regs[cond];
                } else {
                    c = *(u8 *) (context->fp + cond);
                }
                if (c) {
                    if (isreg) {
                        obj = (char *) context->regs[pointer];
                    } else {
                        obj = *(char **) (context->fp + pointer);
                    }
                    del(obj);
                }
                info->action_pointer = p;
                break;
            }
            case 12: {
                u32 pcoffset;
                s32 cinfo_ref;
                if (catcher == ip) {
                    return;
                }
                p                    = _Z22__DecodeUnsignedNumberPcPm(ip + 5, &pcoffset);
                info->action_pointer = _Z20__DecodeSignedNumberPcPl(p, &cinfo_ref);
                break;
            }
            case 13: {
                s32 cinfo_ref;
                CatchInfo *ci;
                p  = _Z20__DecodeSignedNumberPcPl(ip + 1, &cinfo_ref);
                ci = (CatchInfo *) (context->fp + cinfo_ref);
                if (ci->dtor) {
                    if (context->location == ci->location) {
                        context->dtor = ci->dtor;
                    } else {
                        ci->dtor(ci->location, -1);
                    }
                }
                info->action_pointer = p;
                break;
            }
            case 15: {
                u32 types;
                u32 pcoffset;
                s32 cinfo_ref;
                if (catcher == ip) {
                    return;
                }
                p                    = _Z22__DecodeUnsignedNumberPcPm(ip + 1, &types);
                p                    = _Z22__DecodeUnsignedNumberPcPm(p, &pcoffset);
                p                    = _Z20__DecodeSignedNumberPcPl(p, &cinfo_ref);
                info->action_pointer = p + types * 4;
                break;
            }
            case 16: {
                s32 objectptr;
                s32 offset;
                s32 vtoffset;
                volatile s32 vtable;
                Free2Fn fn;
                int isreg = *ip & 0x20;
                char *obj;
                p      = _Z20__DecodeSignedNumberPcPl(ip + 1, &objectptr);
                p      = _Z20__DecodeSignedNumberPcPl(p, &offset);
                vtable = Read32(p);
                p      = _Z20__DecodeSignedNumberPcPl(p + 4, &vtoffset);
                fn     = (Free2Fn) Read32(p);
                p += 4;
                if (isreg) {
                    obj = (char *) context->regs[objectptr];
                } else {
                    obj = *(char **) (context->fp + objectptr);
                }
                fn(obj + offset, vtable + vtoffset);
                info->action_pointer = p;
                break;
            }
            case 17: {
                s32 a;
                s32 b;
                s32 aoffset;
                s32 boffset;
                Free2Fn fn;
                int isreg = *ip & 0x20;
                int isreg2;
                char *obj;
                s32 obj2;
                p      = _Z20__DecodeSignedNumberPcPl(ip + 1, &a);
                p      = _Z20__DecodeSignedNumberPcPl(p, &aoffset);
                isreg2 = *p & 0x20;
                p++;
                p  = _Z20__DecodeSignedNumberPcPl(p, &b);
                p  = _Z20__DecodeSignedNumberPcPl(p, &boffset);
                fn = (Free2Fn) Read32(p);
                p += 4;
                if (isreg) {
                    obj = (char *) context->regs[a];
                } else {
                    obj = *(char **) (context->fp + a);
                }
                if (isreg2) {
                    obj2 = context->regs[b];
                } else {
                    obj2 = *(s32 *) (context->fp + b);
                }
                fn(obj + aoffset, obj2 + boffset);
                info->action_pointer = p;
                break;
            }
            case 18: {
                s32 a;
                s32 b;
                u32 size;
                DtorFn dtor;
                int isreg = *ip & 0x20;
                int isreg2;
                u32 n;
                char *ptr;
                u32 bytes;
                p      = _Z20__DecodeSignedNumberPcPl(ip + 1, &a);
                isreg2 = *p & 0x20;
                p++;
                p    = _Z20__DecodeSignedNumberPcPl(p, &b);
                p    = _Z22__DecodeUnsignedNumberPcPm(p, &size);
                dtor = (DtorFn) Read32(p);
                p += 4;
                if (isreg) {
                    ptr = (char *) context->regs[a];
                } else {
                    ptr = *(char **) (context->fp + a);
                }
                if (isreg2) {
                    bytes = context->regs[b];
                } else {
                    bytes = *(u32 *) (context->fp + b);
                }
                ptr += bytes;
                for (n = bytes / size; n > 0; n--) {
                    ptr -= size;
                    dtor(ptr, -1);
                }
                info->action_pointer = p;
                break;
            }
            case 19: {
                s32 offset;
                info->action_pointer = _Z20__DecodeSignedNumberPcPl(ip + 1, &offset);
                break;
            }
            case 0:
            case 14:
            default:
                _ZSt9terminatev();
                break;
        }
        if (action & 0x80) {
            info->action_pointer = 0;
        }
    }
}
