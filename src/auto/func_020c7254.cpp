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
void func_020c8cec(const char *fmt, ...);
s32 func_02105844(void (*cb)(void *));
s32 func_02106e40(void (*cb)(void *));
s32 func_02105cd8(void (*cb)(void *));
void func_020fbf10(s32);
void func_020c5b60(void *);
void func_020c7f68(void *);
void func_020c7ec4(void *);
void func_020c7a80(void *);
s32 func_020c8164(void);
s32 func_020c7244(void);
void func_020c71f4(s32);
s32 func_020c7bb4(void);
char *func_020c8cc4(s32);
void func_020c70dc(s32);
s32 func_020c7b24(u32);
s32 func_020c7848(void);

extern EntryVec data_021401c4;
extern s32 data_0214019c;
extern volatile s32 data_02140190;
extern s32 data_021401ac;
extern s32 data_02140184;
extern u32 data_021401a8;
extern char data_02135ce8[];
extern char data_021364d8[];
extern char data_02135344[];
extern char data_021364c4[];
extern char data_02135d04[];
extern char data_021367ec[];
extern char data_02135a18[];
extern char data_021367d8[];
extern char data_02135d14[];
extern char data_02136864[];
extern char data_021354a0[];
extern char data_0213684c[];
extern char data_02136838[];
extern char data_0213681c[];
extern char data_02136800[];
extern char data_0213628c[];
extern char data_02135a88[];
extern char data_02136278[];
extern char data_0213634c[];
extern char data_021355d8[];
extern char data_02136334[];
extern char data_02136320[];
extern char data_02136304[];
extern char data_021362e8[];
extern char data_02135d2c[];
extern char *data_02135b84[];
extern char data_02135c6c[];
extern char data_02135c74[];
extern char *data_02135bac[23];
extern char data_02135244[];

static inline void ChangeState(s32 s) {
    func_020c8cec(data_02135c6c, data_02135b84[data_0214019c]);
    data_0214019c = s;
    func_020c8cec(data_02135c74, data_02135b84[data_0214019c]);
}

static inline s32 EndScan(void) {
    s32 r;
    s32 n;

    if (data_0214019c != 2) {
        return 1;
    }
    ChangeState(3);
    func_020c8cec(data_021364d8, data_02135344, data_0214019c);
    data_02140190 = 0x16;
    data_021401ac = 0;
    r             = func_02105844(func_020c5b60);
    if (r == 0) {
        return 1;
    }
    if (r != 2) {
        func_020c8cec(data_021364c4, data_02135344,
                      (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r] : data_02135244);
        if (data_0214019c != 9) {
            data_021401ac = r;
        }
        return 0;
    }
    n = data_02140184;
    while (data_02140190 != 0x17 && data_021401ac == 0 && n > 0) {
        func_020fbf10(0x101d0);
        data_02140190;
        n--;
    }
    return data_021401ac == 0;
}

static inline s32 EndDataSharing(void) {
    s32 r;

    func_020c8cec(data_021367ec, data_02135a18);
    data_02140190 = 0x26;
    if (data_0214019c != 6) {
        return 0;
    }
    ChangeState(3);
    r = func_02106e40(func_020c7f68);
    if (r != 0) {
        func_020c8cec(data_021367d8, data_02135a18,
                      (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r] : data_02135244);
        if (data_0214019c != 9) {
            data_021401ac = r;
        }
        return 0;
    }
    return 1;
}

static inline s32 EndChild(void) {
    s32 r;

    func_020c8cec(data_02136864, data_021354a0, func_020c7244());
    data_021401ac = 0;
    data_02140190 = 0xe;
    func_020c71f4(3);
    r = func_02105cd8(func_020c7ec4);
    if (r == 0) {
        return func_020c7bb4();
    }
    if (r != 2) {
        func_020c8cec(data_0213684c);
        func_020c8cec(data_02136838, data_021354a0, func_020c8cc4(r));
        func_020c70dc(r);
        return 0;
    }
    func_020c7b24(0xf);
    if (data_021401ac == 0) {
        func_020c8cec(data_0213681c);
        return func_020c7bb4();
    }
    func_020c8cec(data_02136800);
    return 0;
}

static inline s32 EndKeySharing(void) {
    s32 r;

    func_020c8cec(data_0213628c, data_02135a88);
    data_02140190 = 0x12;
    r             = func_02106e40(func_020c7f68);
    if (r != 0) {
        func_020c8cec(data_02136278, data_02135a88,
                      (r >= 0 && r < sizeof(data_02135bac) / sizeof(data_02135bac[0])) ? data_02135bac[r] : data_02135244);
        if (data_0214019c != 9) {
            data_021401ac = r;
        }
        ChangeState(9);
        return 0;
    }
    return 1;
}

static inline s32 EndParent(void) {
    s32 r;

    func_020c8cec(data_0213634c, data_021355d8, func_020c7244());
    data_02140190 = 0x14;
    data_021401ac = 0;
    func_020c71f4(3);
    r = func_02105cd8(func_020c7a80);
    if (r == 0) {
        return func_020c7848();
    }
    if (r != 2) {
        func_020c8cec(data_02136334);
        func_020c8cec(data_02136320, data_021355d8, func_020c8cc4(r));
        func_020c70dc(r);
        return 0;
    }
    func_020c7b24(0x15);
    if (data_021401ac == 0) {
        func_020c8cec(data_02136304);
        return func_020c7848();
    }
    func_020c8cec(data_021362e8);
    return 0;
}

s32 func_020c7254(void) {
    if (data_0214019c == 1) {
        func_020c8cec(data_02135ce8);
        return 1;
    }
    data_021401c4.clear();
    if (data_0214019c == 2) {
        return EndScan();
    }
    if (data_0214019c != 6 && data_0214019c != 5 && data_0214019c != 4) {
        func_020c8cec(data_02135d04);
        return func_020c8164();
    }
    switch (data_021401a8) {
        case 3:
            return EndDataSharing();
        case 1:
        case 5:
            func_020c8cec(data_02135d14);
            return EndChild();
        case 2:
            return EndKeySharing();
        case 0:
        case 4:
            return EndParent();
    }
    func_020c8cec(data_02135d2c);
    return 0;
}
}
