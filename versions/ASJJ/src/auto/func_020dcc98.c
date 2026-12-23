/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct BinkIO BinkIO;
typedef struct Bink Bink;
typedef struct BinkSnd BinkSnd;

typedef struct {
    u32 Marker;         /* 0x00 */
    u32 Size;           /* 0x04 */
    u32 Frames;         /* 0x08 */
    u32 LargestFrame;   /* 0x0c */
    u32 InternalFrames; /* 0x10 */
    u32 Width;          /* 0x14 */
    u32 Height;         /* 0x18 */
    u32 FrameRate;      /* 0x1c */
    u32 FrameRateDiv;   /* 0x20 */
    u32 Flags;          /* 0x24 */
    u32 NumTracks;      /* 0x28 */
} BinkHdr;

typedef struct {
    u32 Allocate;
    void *Buffer;
    u32 BufferPitch;
} BinkPlane;

typedef struct {
    BinkPlane YPlane;
    BinkPlane cRPlane;
    BinkPlane cBPlane;
    BinkPlane APlane;
} BinkPlaneSet;

typedef struct {
    s32 TotalFrames;
    u32 YABufferWidth;
    u32 YABufferHeight;
    u32 cRcBBufferWidth;
    u32 cRcBBufferHeight;
    u32 FrameNum;
    BinkPlaneSet Frames[2];
} BinkFB;

struct BinkIO {
    s32 (*ReadHeader)(BinkIO *io, s32 offset, void *dst, u32 size); /* 0x00 */
    s32 (*ReadFrame)(BinkIO *io, u32 frame, u32 offset, void *dst, u32 size); /* 0x04 */
    u32 (*GetBufferSize)(BinkIO *io, u32 size);                    /* 0x08 */
    void (*SetInfo)(BinkIO *io, void *buf, u32 size, u32 filesize, s32 simulate); /* 0x0c */
    s32 (*Idle)(BinkIO *io);                                       /* 0x10 */
    void (*Close)(BinkIO *io);                                     /* 0x14 */
    void *f18;                                                     /* 0x18 */
    Bink *bink;                                                    /* 0x1c */
    u32 ReadError;                                                 /* 0x20 */
    u8 pad24[0x10];                                                /* 0x24 */
    u32 f34;                                                       /* 0x34 */
    u8 pad38[0x10c];                                               /* 0x38 */
};

struct BinkSnd {
    u8 pad00[0x1c];
    void (*Close)(BinkSnd *s); /* 0x1c */
    u8 pad20[0x8];
    u32 BufSize;               /* 0x28 */
    u8 *Buf;                   /* 0x2c */
    u8 *BufEnd;                /* 0x30 */
    u8 *BufRead;               /* 0x34 */
    u8 *BufWrite;              /* 0x38 */
    u32 f3c;                   /* 0x3c */
    u32 f40;                   /* 0x40 */
    u32 f44;                   /* 0x44 */
    u32 f48;                   /* 0x48 */
    u32 f4c;                   /* 0x4c */
    u8 pad50[0x8];
    s32 f58;                   /* 0x58 */
    u8 pad5c[0xc];
    s32 f68;                   /* 0x68 */
    u32 f6c;                   /* 0x6c */
    u8 pad70[0x10c];
};

struct Bink {
    u32 Width;          /* 0x000 */
    u32 Height;         /* 0x004 */
    u32 Frames;         /* 0x008 */
    s32 FrameNum;       /* 0x00c */
    u32 f010;           /* 0x010 */
    s32 FrameRate;      /* 0x014 */
    s32 FrameRateDiv;   /* 0x018 */
    u32 f01c;           /* 0x01c */
    u32 OpenFlags;      /* 0x020 */
    u32 HdrFlags;       /* 0x024 */
    u32 Size;           /* 0x028 */
    u8 pad02c[0x8c];    /* 0x02c */
    BinkFB *fb;         /* 0x0b8 */
    u8 *f0bc;           /* 0x0bc */
    u32 wblocks;        /* 0x0c0 */
    u32 nblocks;        /* 0x0c4 */
    u32 LargestFrame;   /* 0x0c8 */
    u32 InternalFrames; /* 0x0cc */
    s32 NumTracks;      /* 0x0d0 */
    u32 f0d4;           /* 0x0d4 */
    s32 f0d8;           /* 0x0d8 */
    u32 pad0dc[2];      /* 0x0dc */
    void *f0e4;         /* 0x0e4 */
    u8 *preload;        /* 0x0e8 */
    u32 *frameoffs;     /* 0x0ec */
    BinkIO io;          /* 0x0f0 */
    void *iobuf;        /* 0x234 */
    u32 iosize;         /* 0x238 */
    u32 w2;             /* 0x23c */
    u32 h2;             /* 0x240 */
    u32 *trackIdx;      /* 0x244 */
    u32 *trackMax;      /* 0x248 */
    u32 *trackFmt;      /* 0x24c */
    u32 *trackIDs;      /* 0x250 */
    u32 pad254[7];      /* 0x254 */
    u32 f270;           /* 0x270 */
    u32 pad274[5];      /* 0x274 */
    u32 f288;           /* 0x288 */
    u32 f28c;           /* 0x28c */
    u32 pad290[4];      /* 0x290 */
    u32 startTime;      /* 0x2a0 */
    u32 fpsNum;         /* 0x2a4 */
    u32 fpsDiv;         /* 0x2a8 */
    u32 fps;            /* 0x2ac */
    u32 f2b0;           /* 0x2b0 */
    u32 *f2b4[7];       /* 0x2b4 */
    u32 pad2d0[5];      /* 0x2d0 */
    u32 nblocks4;       /* 0x2e4 */
    u32 playing;        /* 0x2e8 */
    u32 f2ec;           /* 0x2ec */
    BinkSnd *tracks;    /* 0x2f0 */
    u32 pad2f4[3];      /* 0x2f4 */
    u32 f300[9];        /* 0x300 */
    u32 pad324[23];     /* 0x324 */
    s32 f380;           /* 0x380 */
    BinkFB *fbcopy;     /* 0x384 */
};

typedef s32 (*BinkOpenFn)(BinkIO *io, const char *name, u32 flags);
typedef s32 (*BinkSndOpenFn)(BinkSnd *s, s32 freq, s32 bits, s32 chans, u32 flags, Bink *bink);

extern u32 data_0213820c;
extern s32 data_02138210;
extern s32 data_02138214;
extern s32 data_02138218;
extern char data_0213821c[];
extern char data_02138230[];
extern char data_02138244[];
extern char data_02138278[];
extern char data_02138288[];
extern BinkSndOpenFn data_021429f4;
extern BinkOpenFn data_021429fc;
extern s32 data_02142a00;
extern s32 data_02142a04;
extern u32 data_02142a08[];
extern u8 data_02142a28;

s32 func_020db514(BinkIO *io, const char *name, u32 flags);
u32 func_020da994(void);
void *func_02107c58(void *dst, const void *src, u32 n);
void func_020de320(char *msg);
void func_020e3748(void *slot, u32 size);
void func_020e1dac(u32 *slots, u32 width);
void *func_020de348(void *b, u32 size);
u32 func_020ddd5c(u32 n, u32 *arr, u32 step, s32 *outIdx, s32 *outFlag);
void func_020ddc70(Bink *bink, BinkFB *fb);
void func_020de37c(void *p);
u32 func_020daa7c(u32 a, u32 b, u32 c);
void func_020dde08(Bink *bink);
u32 func_020df508(u32 freq, u32 chans, u32 x);
f64 func_0210f9cc(f64 a, f64 b);

Bink *func_020dcc98(const char *name, u32 flags) {
    BinkHdr hdr;
    Bink *bink;
    BinkOpenFn open;
    s32 reopen;
    u32 memflag;
    s32 simulate;
    u32 m;
    u32 wb;
    u32 h;
    u32 w;
    u32 i;

    reopen = 0;
    open   = func_020db514;
    if ((flags & 0x4800000) == 0x4800000) {
        flags &= ~0x4800000;
        reopen = 1;
    }
    if (!(flags & 0x4000)) {
        data_0213820c    = 1;
        data_02142a08[0] = 0;
    }
    {
        Bink b        = {0};
        b.startTime   = func_020da994();
        data_02142a28 = 0;
        memflag       = flags & 0x4000000;
        if (memflag) {
            func_02107c58(&hdr, name, sizeof(BinkHdr));
        } else {
            if ((flags & 0x2000000) && data_021429fc) {
                open = data_021429fc;
            }
            data_021429fc = 0;
            if (!open(&b.io, name, reopen ? flags | 0x4800000 : flags)) {
                if (!data_02142a28) {
                    func_020de320(data_0213821c);
                }
                return 0;
            }
            b.io.ReadHeader(&b.io, 0, &hdr, sizeof(BinkHdr));
        }
        if ((hdr.Marker != 0x664b4942 && hdr.Marker != 0x674b4942 && hdr.Marker != 0x684b4942 && hdr.Marker != 0x694b4942) ||
            b.io.ReadError) {
            func_020de320(data_02138230);
        fail:
            if (!(flags & 0x4000000)) {
                b.io.Close(&b.io);
            }
            return 0;
        }
        if (hdr.Frames == 0) {
            func_020de320(data_02138244);
            goto fail;
        }
        b.Width     = hdr.Width;
        b.Height    = hdr.Height;
        b.w2        = hdr.Width;
        b.h2        = hdr.Height;
        b.HdrFlags  = hdr.Flags;
        b.wblocks   = (hdr.Width + 15) >> 4;
        b.OpenFlags = (flags & ~0x70000000) | (hdr.Flags & 0x20000);
        if (!(hdr.Flags & 0x100000)) {
            b.OpenFlags &= ~0x100000;
        }
        m = flags & 0x70000000;
        if (m != 0x70000000) {
            if (m) {
                b.OpenFlags |= m;
            } else {
                b.OpenFlags |= hdr.Flags & 0x70000000;
            }
            switch (b.OpenFlags & 0x70000000) {
                case 0x10000000:
                case 0x20000000:
                    b.Height <<= 1;
                    break;
                case 0x30000000:
                    b.Width <<= 1;
                    break;
                case 0x40000000:
                case 0x50000000:
                    b.Width <<= 1;
                    b.Height <<= 1;
                    break;
            }
        }
        if (hdr.Marker == 0x664b4942 || hdr.Marker == 0x674b4942) {
            b.OpenFlags |= 0x18000;
        } else if (hdr.Marker == 0x684b4942) {
            b.OpenFlags |= 0x8000;
        }
        b.Frames         = hdr.Frames;
        b.InternalFrames = hdr.InternalFrames;
        if ((flags & 0x1000) && data_02138218 != -1) {
            b.FrameRate    = data_02138218;
            b.FrameRateDiv = data_02142a00;
            data_02138218  = -1;
        } else {
            b.FrameRate    = hdr.FrameRate;
            b.FrameRateDiv = hdr.FrameRateDiv;
        }
        b.fpsNum       = hdr.FrameRate;
        b.fpsDiv       = hdr.FrameRateDiv;
        b.Size         = hdr.Size;
        b.NumTracks    = hdr.NumTracks;
        b.LargestFrame = hdr.LargestFrame;
        b.nblocks      = b.wblocks * ((b.Height + 15) >> 4);
        b.nblocks4     = b.nblocks >> 2;
        b.fps          = (hdr.FrameRate + (hdr.FrameRateDiv >> 1)) / hdr.FrameRateDiv;
        if (b.fps == 0) {
            b.fps = 1;
        }
        func_020e3748(&b.f0bc, b.nblocks + 16);
        func_020e3748(&b.f2b4[0], b.fps << 2);
        func_020e3748(&b.f2b4[1], b.fps << 2);
        func_020e3748(&b.f2b4[2], b.fps << 2);
        func_020e3748(&b.f2b4[3], b.fps << 2);
        func_020e3748(&b.f2b4[4], b.fps << 2);
        func_020e3748(&b.f2b4[5], b.fps << 2);
        func_020e3748(&b.f2b4[6], b.fps << 2);
        func_020e3748(&b.tracks, (data_0213820c ? data_0213820c : 1) * sizeof(BinkSnd));
        func_020e3748(&b.trackIdx, data_0213820c << 2);
        func_020e1dac(b.f300, (b.Width + 15) & ~15);
        func_020e3748(&b.f300[0], b.f300[0]);
        func_020e3748(&b.f300[1], b.f300[1]);
        func_020e3748(&b.f300[2], b.f300[2]);
        func_020e3748(&b.f300[3], b.f300[3]);
        func_020e3748(&b.f300[4], b.f300[4]);
        func_020e3748(&b.f300[5], b.f300[5]);
        func_020e3748(&b.f300[6], b.f300[6]);
        func_020e3748(&b.f300[7], b.f300[7]);
        func_020e3748(&b.f300[8], b.f300[8]);
        if (!memflag) {
            func_020e3748(&b.frameoffs, (b.InternalFrames + 1) * 4);
            func_020e3748(&b.trackMax, b.NumTracks << 2);
            func_020e3748(&b.trackFmt, b.NumTracks << 2);
            func_020e3748(&b.trackIDs, b.NumTracks << 2);
        }
        bink = func_020de348(&b, sizeof(Bink));
        if (!bink) {
        nomem:
            func_020de320(data_02138278);
            goto fail;
        }
        func_02107c58(bink, &b, sizeof(Bink));
        bink->io.bink  = bink;
        *bink->f2b4[1] = 0;
        *bink->f2b4[2] = 0;
        *bink->f2b4[3] = 0;
        *bink->f2b4[4] = 0;
        *bink->f2b4[5] = 0;
        *bink->f2b4[6] = 0;
        if (memflag) {
            u32 *t          = (u32 *) (name + 0x2c);
            bink->trackMax  = t;
            bink->trackFmt  = t + bink->NumTracks;
            bink->trackIDs  = t + bink->NumTracks * 2;
            bink->frameoffs = t + bink->NumTracks * 3;
        } else {
            bink->io.ReadHeader(&bink->io, -1, bink->trackMax, bink->NumTracks << 2);
            bink->io.ReadHeader(&bink->io, -1, bink->trackFmt, bink->NumTracks << 2);
            bink->io.ReadHeader(&bink->io, -1, bink->trackIDs, bink->NumTracks << 2);
            bink->io.ReadHeader(&bink->io, -1, bink->frameoffs, (bink->InternalFrames + 1) << 2);
            if (bink->io.ReadError) {
                func_020de320(data_02138288);
                goto fail;
            }
        }
        bink->f0d4 = func_020ddd5c(bink->Frames, bink->frameoffs, bink->fps, &bink->f0d8, &bink->f380);
        if (!(flags & 0x400)) {
            BinkFB fb;
            s32 alloc;
            s32 k;
            func_020ddc70(bink, &fb);
            alloc = 0;
            for (k = 0; k < fb.TotalFrames; k++) {
                if (fb.Frames[k].YPlane.Allocate) {
                    func_020e3748(&fb.Frames[k].YPlane.Buffer, fb.YABufferWidth * fb.YABufferHeight);
                    alloc                           = 1;
                    fb.Frames[k].YPlane.BufferPitch = fb.YABufferWidth;
                }
                if (fb.Frames[k].cRPlane.Allocate) {
                    func_020e3748(&fb.Frames[k].cRPlane.Buffer, fb.cRcBBufferWidth * fb.cRcBBufferHeight);
                    alloc                            = 1;
                    fb.Frames[k].cRPlane.BufferPitch = fb.cRcBBufferWidth;
                }
                if (fb.Frames[k].cBPlane.Allocate) {
                    func_020e3748(&fb.Frames[k].cBPlane.Buffer, fb.cRcBBufferWidth * fb.cRcBBufferHeight);
                    alloc                            = 1;
                    fb.Frames[k].cBPlane.BufferPitch = fb.cRcBBufferWidth;
                }
                if (fb.Frames[k].APlane.Allocate) {
                    func_020e3748(&fb.Frames[k].APlane.Buffer, fb.YABufferWidth * fb.YABufferHeight);
                    alloc                           = 1;
                    fb.Frames[k].APlane.BufferPitch = fb.YABufferWidth;
                }
            }
            for (; k < 2; k++) {
                fb.Frames[k].YPlane.Buffer  = 0;
                fb.Frames[k].cRPlane.Buffer = 0;
                fb.Frames[k].cBPlane.Buffer = 0;
                fb.Frames[k].YPlane.Buffer  = 0;
            }
            if (alloc) {
                bink->fbcopy = func_020de348(bink, sizeof(BinkFB));
                if (!bink->fbcopy) {
                freebink:
                    func_020de37c(bink);
                    goto nomem;
                }
                bink->fb = bink->fbcopy;
                func_02107c58(bink->fb, &fb, sizeof(BinkFB));
            }
        }
        if ((flags & 0x1000000) && data_02138214 != -1) {
            bink->iosize  = data_02138214;
            data_02138214 = -1;
        } else {
            bink->iosize = bink->f0d4;
        }
        if ((flags & 0x400000) && (simulate = data_02138210) != -1) {
            data_02138210 = -1;
        } else {
            simulate = 0;
        }
        if (memflag) {
            bink->preload = (u8 *) name + (*bink->frameoffs & ~1);
        } else {
            bink->iosize = bink->io.GetBufferSize(&bink->io, bink->iosize);
            if (bink->iosize >= bink->Size * 9 / 10) {
                flags |= 0x2000;
                bink->OpenFlags |= 0x2000;
            }
            if (flags & 0x2000) {
                u32 sz        = bink->Size + 8 - (*bink->frameoffs & ~1);
                bink->preload = func_020de348(bink, sz);
                if (!bink->preload) {
                    if (bink->fb) {
                        func_020de37c(bink->fb);
                    }
                    goto freebink;
                }
                bink->io.SetInfo(&bink->io, 0, 0, bink->Size + 8, simulate);
                bink->io.ReadFrame(&bink->io, 0, *bink->frameoffs & ~1, bink->preload, sz);
                bink->io.Close(&bink->io);
                bink->io.f34 = 0;
            } else {
                func_020e3748(&bink->f0e4, bink->LargestFrame);
                bink->iobuf = func_020de348(bink, bink->iosize);
                if (!bink->iobuf) {
                    bink->iosize = 0;
                }
                bink->io.SetInfo(&bink->io, bink->iobuf, bink->iosize, bink->Size + 8, simulate);
            }
        }
        bink->f0bc[bink->nblocks] = 0;
        bink->FrameNum            = -1;
        if (bink->FrameRate == 0) {
            bink->f270 = 2000;
        } else {
            bink->f270 = func_020daa7c(2000, bink->FrameRateDiv, bink->FrameRate);
        }
        bink->f28c = 1;
        func_020dde08(bink);
        bink->startTime   = func_020da994() - bink->startTime;
        bink->tracks->f6c = 0x10000;
        bink->playing     = 0;
        if (bink->NumTracks && data_0213820c) {
            for (i = 0; i < data_0213820c; i++) {
                s32 j;
                for (j = 0; j < bink->NumTracks; j++) {
                    if (bink->trackIDs[j] == data_02142a08[i]) {
                        bink->trackIdx[bink->playing++] = j;
                        break;
                    }
                }
            }
        }
        data_0213820c    = 1;
        data_02142a08[0] = 0;
        for (i = 0; i < bink->playing;) {
            s32 rdiv;
            s32 freq;
            void *sopen;
            u32 *fmt;
            u32 *idx;
            bink->tracks[i].Buf = 0;
            fmt                 = bink->trackFmt;
            idx                 = bink->trackIdx;
            if (((fmt[idx[i]] >> 31) || ((fmt[idx[i]] >> 28) & 1)) && (sopen = (void *) data_021429f4) != 0) {
                freq = fmt[idx[i]] & 0xffff;
                if (b.FrameRate && (rdiv = b.FrameRateDiv) != 0) {
                    freq = (s32) func_0210f9cc((f64) (s32) b.fpsDiv * ((f64) freq * (f64) b.FrameRate),
                                               (f64) rdiv * (f64) (s32) b.fpsNum);
                }
                if (((BinkSndOpenFn) sopen)(&bink->tracks[i], freq, (((fmt[idx[i]] >> 30) & 1) << 3) + 8,
                                            ((fmt[idx[i]] >> 29) & 1) + 1, bink->OpenFlags, bink)) {
                    s32 x;
                    if (bink->tracks[i].f58 == 0) {
                        bink->tracks[i].f58 = -1;
                    }
                    bink->tracks[i].BufSize = (bink->trackMax[bink->trackIdx[i]] + 255) & ~255;
                    bink->tracks[i].Buf     = func_020de348(bink, bink->tracks[i].BufSize);
                    if (bink->tracks[i].Buf == 0) {
                        bink->tracks[i].Close(&bink->tracks[i]);
                    } else {
                        data_02142a04++;
                        bink->tracks[i].f44      = (((bink->trackFmt[bink->trackIdx[i]] >> 30) & 1) << 3) ? 0 : 1;
                        bink->tracks[i].BufEnd   = bink->tracks[i].Buf + bink->tracks[i].BufSize;
                        bink->tracks[i].BufRead  = bink->tracks[i].Buf;
                        bink->tracks[i].BufWrite = bink->tracks[i].Buf;
                        bink->tracks[i].f4c = func_020daa7c(freq * (((bink->trackFmt[bink->trackIdx[i]] >> 29) & 1) + 1) * 2,
                                                            0x2ee - bink->tracks[i].f68, 1000) &
                                              ~3;
                        if (bink->tracks[i].f4c > bink->tracks[i].BufSize) {
                            bink->tracks[i].f4c = bink->tracks[i].BufSize;
                        }
                        x = 0;
                        if (!(bink->trackFmt[bink->trackIdx[i]] >> 31) && ((bink->trackFmt[bink->trackIdx[i]] >> 28) & 1)) {
                            x = 1;
                        }
                        bink->tracks[i].f3c = func_020df508(bink->trackFmt[((u32 *) bink->trackIdx)[i]] & 0xffff,
                                                            ((bink->trackFmt[((u32 *) bink->trackIdx)[i]] >> 29) & 1) + 1, x);
                        bink->tracks[i].f48 = bink->Frames - (bink->fpsNum * 3) / (bink->fpsDiv << 2);
                        bink->tracks[i].f40 = 0;
                    }
                }
            }
            if (bink->tracks[i].f6c == 0) {
                bink->tracks[i].f6c = 0x10000;
            }
            if (!bink->tracks[i].Buf) {
                bink->playing--;
                func_02107c58(&bink->trackIdx[i], &bink->trackIdx[i + 1], (bink->playing - i) * 4);
            } else {
                i++;
            }
        }
        if (bink->playing) {
            bink->f288 = 1;
        }
        if (!bink->preload && !(flags & 0x200000)) {
            while (bink->io.Idle(&bink->io)) {
            }
        }
        return bink;
    }
}
