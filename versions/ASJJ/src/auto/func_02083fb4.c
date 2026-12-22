/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 bg;
    u16 tile;
    u16 palette;
} FrameTiles;

extern int data_027e0000;
extern FrameTiles data_0213e098[];

extern void func_0203c7e4(s32 bg, s32 x, s32 y, s32 w, s32 h, u16 entry);

/* Draws a 3x3 tile frame (corners, edges and centre) on the background of the current screen. */
void func_02083fb4(u8 x, u8 y, u8 w, u8 h) {
    u8 right;
    u8 bottom;

    func_0203c7e4(data_0213e098[data_027e0000].bg, x, y, 1, 1,
                  data_0213e098[data_027e0000].tile | (data_0213e098[data_027e0000].palette << 12));
    func_0203c7e4(data_0213e098[data_027e0000].bg, x + 1, y, w - 2, 1,
                  (data_0213e098[data_027e0000].tile + 1) | (data_0213e098[data_027e0000].palette << 12));
    right = x + w - 1;
    func_0203c7e4(data_0213e098[data_027e0000].bg, right, y, 1, 1,
                  (data_0213e098[data_027e0000].tile + 2) | (data_0213e098[data_027e0000].palette << 12));
    func_0203c7e4(data_0213e098[data_027e0000].bg, x, y + 1, 1, h - 2,
                  (data_0213e098[data_027e0000].tile + 3) | (data_0213e098[data_027e0000].palette << 12));
    func_0203c7e4(data_0213e098[data_027e0000].bg, right, y + 1, 1, h - 2,
                  (data_0213e098[data_027e0000].tile + 5) | (data_0213e098[data_027e0000].palette << 12));
    bottom = y + h - 1;
    func_0203c7e4(data_0213e098[data_027e0000].bg, x, bottom, 1, 1,
                  (data_0213e098[data_027e0000].tile + 6) | (data_0213e098[data_027e0000].palette << 12));
    func_0203c7e4(data_0213e098[data_027e0000].bg, x + 1, bottom, w - 2, 1,
                  (data_0213e098[data_027e0000].tile + 7) | (data_0213e098[data_027e0000].palette << 12));
    func_0203c7e4(data_0213e098[data_027e0000].bg, right, bottom, 1, 1,
                  (data_0213e098[data_027e0000].tile + 8) | (data_0213e098[data_027e0000].palette << 12));
    func_0203c7e4(data_0213e098[data_027e0000].bg, x + 1, y + 1, w - 2, h - 2,
                  (data_0213e098[data_027e0000].tile + 4) | (data_0213e098[data_027e0000].palette << 12));
}
