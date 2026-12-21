/* compiler: 1.2/sp2p3 */
typedef struct Func01ffe084Dma {
    // volatile: DMA source register (0x040000B0 + ch * 12)
    volatile unsigned src;
    // volatile: DMA destination register (0x040000B4 + ch * 12)
    volatile unsigned dst;
    // volatile: DMA control register (0x040000B8 + ch * 12)
    volatile unsigned cnt;
} Func01ffe084Dma;

int func_01ffe084(int ch, unsigned a, unsigned b, unsigned c) {
    Func01ffe084Dma *d = (Func01ffe084Dma *) (0x040000B0 + ch * 12);
    d->src             = a;
    d->dst             = b;
    d->cnt             = c;
    *(volatile unsigned *) 0x040000B0;
    *(volatile unsigned *) 0x040000B0;
    if (ch == 0) {
        d->src = 0;
        d->dst = 0;
        d->cnt = 0x81400001;
    }
    *(volatile unsigned *) 0x040000B0;
    return *(volatile unsigned *) 0x040000B0;
}
