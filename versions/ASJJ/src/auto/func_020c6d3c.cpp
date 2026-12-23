/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "m2c.h"

struct Data {
    u32 x0;
    char name[12];
    u8 rest[0xb0];
};

struct Entry {
    Data d;
    s32 timer;
};

class Alloc {};

struct EntryVec {
    Entry *data;
    u32 count, cap;

    Alloc get_alloc() const {
        return Alloc();
    }

    Entry *begin() {
        return data;
    }

    Entry *end() {
        return data + count;
    }

    void erase(u32 first, u32 last) {
        Alloc a = get_alloc();
        (void) a;
        count -= last - first;
    }

    void clear() {
        erase(0, count);
    }
};

extern "C" {
void func_020c87d4(const char *fmt, ...);
s32 func_02105330(void (*cb)(void *));
s32 func_0210692c(void (*cb)(void *));
s32 func_021057c4(void (*cb)(void *));
void func_020fb9fc(s32);
void func_020c5648(void *);
void func_020c7a50(void *);
void func_020c79ac(void *);
void func_020c7568(void *);
s32 func_020c7c4c(void);
s32 func_020c6d2c(void);
void func_020c6cdc(s32);
s32 func_020c769c(void);
char *func_020c87ac(s32);
void func_020c6bc4(s32);
s32 func_020c760c(u32);
s32 func_020c7330(void);

extern EntryVec data_0213fcec;
extern s32 data_0213fcc4;
extern volatile s32 data_0213fcb8;
extern s32 data_0213fcd4;
extern s32 data_0213fcac;
extern u32 data_0213fcd0;
extern char data_021357d4[];
extern char data_02135fc4[];
extern char data_02134e30[];
extern char data_02135fb0[];
extern char data_021357f0[];
extern char data_021362d8[];
extern char data_02135504[];
extern char data_021362c4[];
extern char data_02135800[];
extern char data_02136350[];
extern char data_02134f8c[];
extern char data_02136338[];
extern char data_02136324[];
extern char data_02136308[];
extern char data_021362ec[];
extern char data_02135d78[];
extern char data_02135574[];
extern char data_02135d64[];
extern char data_02135e38[];
extern char data_021350c4[];
extern char data_02135e20[];
extern char data_02135e0c[];
extern char data_02135df0[];
extern char data_02135dd4[];
extern char data_02135818[];
extern char *data_02135670[];
extern char data_02135758[];
extern char data_02135760[];
extern char *data_02135698[23];
extern char data_02134d30[];

static inline void ChangeState(s32 s) {
    func_020c87d4(data_02135758, data_02135670[data_0213fcc4]);
    data_0213fcc4 = s;
    func_020c87d4(data_02135760, data_02135670[data_0213fcc4]);
}

static inline s32 EndScan(void) {
    s32 r;
    s32 n;

    if (data_0213fcc4 != 2) {
        return 1;
    }
    ChangeState(3);
    func_020c87d4(data_02135fc4, data_02134e30, data_0213fcc4);
    data_0213fcb8 = 0x16;
    data_0213fcd4 = 0;
    r             = func_02105330(func_020c5648);
    if (r == 0) {
        return 1;
    }
    if (r != 2) {
        func_020c87d4(data_02135fb0, data_02134e30,
                      (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r] : data_02134d30);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = r;
        }
        return 0;
    }
    n = data_0213fcac;
    while (data_0213fcb8 != 0x17 && data_0213fcd4 == 0 && n > 0) {
        func_020fb9fc(0x101d0);
        data_0213fcb8;
        n--;
    }
    return data_0213fcd4 == 0;
}

static inline s32 EndDataSharing(void) {
    s32 r;

    func_020c87d4(data_021362d8, data_02135504);
    data_0213fcb8 = 0x26;
    if (data_0213fcc4 != 6) {
        return 0;
    }
    ChangeState(3);
    r = func_0210692c(func_020c7a50);
    if (r != 0) {
        func_020c87d4(data_021362c4, data_02135504,
                      (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r] : data_02134d30);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = r;
        }
        return 0;
    }
    return 1;
}

static inline s32 EndChild(void) {
    s32 r;

    func_020c87d4(data_02136350, data_02134f8c, func_020c6d2c());
    data_0213fcd4 = 0;
    data_0213fcb8 = 0xe;
    func_020c6cdc(3);
    r = func_021057c4(func_020c79ac);
    if (r == 0) {
        return func_020c769c();
    }
    if (r != 2) {
        func_020c87d4(data_02136338);
        func_020c87d4(data_02136324, data_02134f8c, func_020c87ac(r));
        func_020c6bc4(r);
        return 0;
    }
    func_020c760c(0xf);
    if (data_0213fcd4 == 0) {
        func_020c87d4(data_02136308);
        return func_020c769c();
    }
    func_020c87d4(data_021362ec);
    return 0;
}

static inline s32 EndKeySharing(void) {
    s32 r;

    func_020c87d4(data_02135d78, data_02135574);
    data_0213fcb8 = 0x12;
    r             = func_0210692c(func_020c7a50);
    if (r != 0) {
        func_020c87d4(data_02135d64, data_02135574,
                      (r >= 0 && r < sizeof(data_02135698) / sizeof(data_02135698[0])) ? data_02135698[r] : data_02134d30);
        if (data_0213fcc4 != 9) {
            data_0213fcd4 = r;
        }
        ChangeState(9);
        return 0;
    }
    return 1;
}

static inline s32 EndParent(void) {
    s32 r;

    func_020c87d4(data_02135e38, data_021350c4, func_020c6d2c());
    data_0213fcb8 = 0x14;
    data_0213fcd4 = 0;
    func_020c6cdc(3);
    r = func_021057c4(func_020c7568);
    if (r == 0) {
        return func_020c7330();
    }
    if (r != 2) {
        func_020c87d4(data_02135e20);
        func_020c87d4(data_02135e0c, data_021350c4, func_020c87ac(r));
        func_020c6bc4(r);
        return 0;
    }
    func_020c760c(0x15);
    if (data_0213fcd4 == 0) {
        func_020c87d4(data_02135df0);
        return func_020c7330();
    }
    func_020c87d4(data_02135dd4);
    return 0;
}

s32 func_020c6d3c(void) {
    if (data_0213fcc4 == 1) {
        func_020c87d4(data_021357d4);
        return 1;
    }
    data_0213fcec.clear();
    if (data_0213fcc4 == 2) {
        return EndScan();
    }
    if (data_0213fcc4 != 6 && data_0213fcc4 != 5 && data_0213fcc4 != 4) {
        func_020c87d4(data_021357f0);
        return func_020c7c4c();
    }
    switch (data_0213fcd0) {
        case 3:
            return EndDataSharing();
        case 1:
        case 5:
            func_020c87d4(data_02135800);
            return EndChild();
        case 2:
            return EndKeySharing();
        case 0:
        case 4:
            return EndParent();
    }
    func_020c87d4(data_02135818);
    return 0;
}
}
