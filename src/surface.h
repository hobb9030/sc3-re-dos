/* A rectangle of pixels in movable memory (video.c, sprite.c). */
#ifndef SURFACE_H
#define SURFACE_H

#pragma pack(1)
struct surface {                /* 0x11 bytes */
    short x, y;                 /* +0x00 */
    unsigned short w, h;        /* +0x04 */
    unsigned char **pixels;     /* +0x08: movable memory handle */
    unsigned size;              /* +0x0C */
    char packed;                /* +0x10: pixels are compressed */
};
#pragma pack()

#endif
