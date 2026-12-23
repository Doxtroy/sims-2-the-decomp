/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 data_0213dfc0;

static inline void SetDiv(s32 numer, s32 denom) {
    *(volatile u16 *) 0x04000280 = 0;
    *(volatile s32 *) 0x04000290 = numer;
    *(volatile u64 *) 0x04000298 = (u32) denom;
}

static inline s32 GetRem(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
    return *(volatile s32 *) 0x040002A8;
}

static inline s32 GetQuot(void) {
    while (*(volatile u16 *) 0x04000280 & 0x8000) {
    }
    return *(volatile s32 *) 0x040002A0;
}

u8 *func_02051d90(s32 value, u8 *buf) {
    u8 *p     = buf;
    s32 digit = -1;

    if (value < 0) {
        *p++  = '-';
        value = -value;
    }
    if (value >= 1000000000) {
        SetDiv(value, 1000000000);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
        *p++  = data_0213dfc0;
    }
    if (value >= 100000000 || digit != -1) {
        SetDiv(value, 100000000);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
    }
    if (value >= 10000000 || digit != -1) {
        SetDiv(value, 10000000);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
    }
    if (value >= 1000000 || digit != -1) {
        SetDiv(value, 1000000);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
        *p++  = data_0213dfc0;
    }
    if (value >= 100000 || digit != -1) {
        SetDiv(value, 100000);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
    }
    if (value >= 10000 || digit != -1) {
        SetDiv(value, 10000);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
    }
    if (value >= 1000 || digit != -1) {
        SetDiv(value, 1000);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
        *p++  = data_0213dfc0;
    }
    if (value >= 100 || digit != -1) {
        SetDiv(value, 100);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
    }
    if (value >= 10 || digit != -1) {
        SetDiv(value, 10);
        value = GetRem();
        digit = GetQuot();
        *p++  = digit + '0';
    }
    *p++ = value + '0';
    *p   = 0;
    return buf;
}
