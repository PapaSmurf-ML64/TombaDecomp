#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} ModelVector;

typedef struct {
    u32 header;
    u8 color[4][4];
    u16 page, clut;
    u8 uv[4][2];
    ModelVector vertices[4], normals[4];
    ModelVector *vertexTable, *normalTable;
    u16 vertex[4], normal[4];
} ModelPacket;

extern u32 *D_8009B290;
extern ModelVector *D_8009B294, *D_8009B298;
extern u8 *D_8009B29C;
extern s32 D_8009B2A0;

s32 get_tim_addr(u32 *data, TimImage *image);
s32 get_tmd_addr(u32 *data, s32 index, u8 **primitives, ModelVector **vertices, ModelVector **normals);
s32 unpack_packet(u8 *src, ModelPacket *packet);
s32 GetGraphDebug(void);

/* Set the cursor for subsequent TIM reads. */
s32 OpenTIM(void *data) {
    D_8009B290 = data;
    return 0;
}

/* Decode one TIM and advance the cursor by its length in words. */
s32 ReadTIM(TimImage *image) {
    s32 words = get_tim_addr(D_8009B290, image);

    if (words == -1) {
        return 0;
    }
    D_8009B290 += words;
    return (s32)image;
}

/* Select a model object and record its primitive count. */
s32 OpenTMD(u32 *data, s32 index) {
    D_8009B2A0 = get_tmd_addr(data, index, &D_8009B29C, &D_8009B294, &D_8009B298);
    return D_8009B2A0;
}

/* Unpack one primitive and copy its indexed normals and vertices. */
ModelPacket *ReadTMD(ModelPacket *packet) {
    ModelVector *normals, *vertices;
    s32 size = unpack_packet(D_8009B29C, packet);

    if (size < 0) {
        return 0;
    }
    packet->vertexTable = vertices = D_8009B294;
    packet->normalTable = normals = D_8009B298;
    D_8009B29C += size;
    packet->normals[0].x = normals[packet->normal[0]].x;
    packet->normals[0].y = normals[packet->normal[0]].y;
    packet->normals[0].z = normals[packet->normal[0]].z;
    packet->normals[1].x = normals[packet->normal[1]].x;
    packet->normals[1].y = normals[packet->normal[1]].y;
    packet->normals[1].z = normals[packet->normal[1]].z;
    packet->normals[2].x = normals[packet->normal[2]].x;
    packet->normals[2].y = normals[packet->normal[2]].y;
    packet->normals[2].z = normals[packet->normal[2]].z;
    packet->normals[3].x = normals[packet->normal[3]].x;
    packet->normals[3].y = normals[packet->normal[3]].y;
    packet->normals[3].z = normals[packet->normal[3]].z;
    packet->vertices[0].x = vertices[packet->vertex[0]].x;
    packet->vertices[0].y = vertices[packet->vertex[0]].y;
    packet->vertices[0].z = vertices[packet->vertex[0]].z;
    packet->vertices[1].x = vertices[packet->vertex[1]].x;
    packet->vertices[1].y = vertices[packet->vertex[1]].y;
    packet->vertices[1].z = vertices[packet->vertex[1]].z;
    packet->vertices[2].x = vertices[packet->vertex[2]].x;
    packet->vertices[2].y = vertices[packet->vertex[2]].y;
    packet->vertices[2].z = vertices[packet->vertex[2]].z;
    packet->vertices[3].x = vertices[packet->vertex[3]].x;
    packet->vertices[3].y = vertices[packet->vertex[3]].y;
    packet->vertices[3].z = vertices[packet->vertex[3]].z;
    return packet;
}

extern const char D_80015DDC[], D_80015DE8[], D_80015DF4[];

/* Locate the optional palette and pixel data blocks and return the TIM size in words. */
s32 get_tim_addr(u32 *data, TimImage *image) {
    u32 palette, pixels;

    if (*data++ != 0x10) {
        return -1;
    }
    image->mode = *data++;
    if (GetGraphDebug() == 2) {
        printf(D_80015DDC, 0x10);
    }
    if (GetGraphDebug() == 2) {
        printf(D_80015DE8, image->mode);
    }
    if (GetGraphDebug() == 2) {
        printf(D_80015DF4, data);
    }
    if (image->mode & 8) {
        palette = *data / 4;
        image->clutRect = (TileRect *)(data + 1);
        image->clutData = data + 3;
        data += palette;
    } else {
        palette = 0;
        image->clutRect = 0;
        image->clutData = 0;
    }
    pixels = *data / 4;
    image->pixelRect = (TileRect *)(data + 1);
    image->pixelData = data + 3;
    return 2 + palette + pixels;
}

typedef struct {
    u32 vertexOffset, vertexCount;
    u32 normalOffset, normalCount;
    u32 primitiveOffset, primitiveCount;
    s32 scale;
} ModelObject;

extern const char D_80015E04[], D_80015E18[], D_80015E40[], D_80015E58[], D_80015E70[];

/* Resolve one object's table offsets relative to the start of the object list. */
s32 get_tmd_addr(u32 *data, s32 index, u8 **primitives, ModelVector **vertices, ModelVector **normals) {
    ModelObject *objects = (ModelObject *)(data + 3);

    if (GetGraphDebug() == 2) {
        printf(D_80015E04);
    }
    if (GetGraphDebug() == 2) {
        printf(D_80015E18, data[0], data[1], data[2], index);
    }
    if (GetGraphDebug() == 2) {
        printf(D_80015E40, objects[index].vertexOffset, objects[index].vertexCount);
    }
    if (GetGraphDebug() == 2) {
        printf(D_80015E58, objects[index].normalOffset, objects[index].normalCount);
    }
    if (GetGraphDebug() == 2) {
        printf(D_80015E70, objects[index].primitiveOffset, objects[index].primitiveCount);
    }
    *vertices = (ModelVector *)((u8 *)objects + objects[index].vertexOffset);
    *normals = (ModelVector *)((u8 *)objects + objects[index].normalOffset);
    *primitives = (u8 *)objects + objects[index].primitiveOffset;
    return objects[index].primitiveCount;
}

extern const char D_80015E88[], D_80015E90[], D_80015E98[], D_80015EA0[];
extern const char D_80015EA8[], D_80015EAC[], D_80015EB0[], D_80015EB8[];
extern const char D_80015EC0[], D_80015EC8[], D_80015ED0[], D_80015ED8[];
extern const char D_80015EE0[], D_80015EE4[], D_80015EE8[], D_80015EF0[];
extern const char D_80015EF8[];

#define HALF(offset) (*(u16 *)&src[offset])
#define COPY_COLOR(i, offset) { \
    packet->color[i][0] = src[offset]; \
    packet->color[i][1] = src[(offset) + 1]; \
    packet->color[i][2] = src[(offset) + 2]; \
}
#define COPY_UV(i, offset) { \
    packet->uv[i][0] = src[offset]; \
    packet->uv[i][1] = src[(offset) + 1]; \
}

/* Decode polygon attributes and indices, ignoring the semitransparency bit for dispatch. */
s32 unpack_packet(u8 *src, ModelPacket *packet) {
    memset(packet, 0, sizeof(*packet));
    packet->header = *(u32 *)src;
    switch (packet->header & ~0x02000000) {
    case 0x20000304: /* Flat triangle */
        if (GetGraphDebug() == 2) {
            printf(D_80015E88);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 4);
        COPY_COLOR(2, 4);
        packet->vertex[0] = HALF(10);
        packet->vertex[1] = HALF(12);
        packet->vertex[2] = HALF(14);
        packet->normal[0] = HALF(8);
        packet->normal[1] = HALF(8);
        packet->normal[2] = HALF(8);
        return 16;
    case 0x30000406: /* Gouraud triangle */
        if (GetGraphDebug() == 2) {
            printf(D_80015E90);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 4);
        COPY_COLOR(2, 4);
        packet->vertex[0] = HALF(10);
        packet->vertex[1] = HALF(14);
        packet->vertex[2] = HALF(18);
        packet->normal[0] = HALF(8);
        packet->normal[1] = HALF(12);
        packet->normal[2] = HALF(16);
        return 20;
    case 0x24000507: /* Flat textured triangle */
        if (GetGraphDebug() == 2) {
            printf(D_80015E98);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        packet->vertex[0] = HALF(18);
        packet->vertex[1] = HALF(20);
        packet->vertex[2] = HALF(22);
        packet->normal[0] = HALF(16);
        packet->normal[1] = HALF(16);
        packet->normal[2] = HALF(16);
        return 24;
    case 0x34000609: /* Gouraud textured triangle */
        if (GetGraphDebug() == 2) {
            printf(D_80015EA0);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        packet->vertex[0] = HALF(18);
        packet->vertex[1] = HALF(22);
        packet->vertex[2] = HALF(26);
        packet->normal[0] = HALF(16);
        packet->normal[1] = HALF(20);
        packet->normal[2] = HALF(24);
        return 28;
    case 0x21010304: /* Flat triangle, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EA8);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 4);
        COPY_COLOR(2, 4);
        packet->vertex[0] = HALF(8);
        packet->vertex[1] = HALF(10);
        packet->vertex[2] = HALF(12);
        return 16;
    case 0x31010506: /* Gouraud triangle, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EAC);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 8);
        COPY_COLOR(2, 12);
        packet->vertex[0] = HALF(16);
        packet->vertex[1] = HALF(18);
        packet->vertex[2] = HALF(20);
        return 24;
    case 0x25010607: /* Flat textured triangle, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EB0);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        COPY_COLOR(0, 16);
        COPY_COLOR(1, 16);
        COPY_COLOR(2, 16);
        packet->vertex[0] = HALF(20);
        packet->vertex[1] = HALF(22);
        packet->vertex[2] = HALF(24);
        return 28;
    case 0x35010809: /* Gouraud textured triangle, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EB8);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        packet->vertex[0] = HALF(28);
        packet->vertex[1] = HALF(30);
        packet->vertex[2] = HALF(32);
        COPY_COLOR(0, 16);
        COPY_COLOR(1, 20);
        COPY_COLOR(2, 24);
        return 36;
    case 0x28000405: /* Flat quad */
        if (GetGraphDebug() == 2) {
            printf(D_80015EC0);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 4);
        COPY_COLOR(2, 4);
        COPY_COLOR(3, 4);
        packet->vertex[0] = HALF(10);
        packet->vertex[1] = HALF(12);
        packet->vertex[2] = HALF(14);
        packet->vertex[3] = HALF(16);
        packet->normal[0] = HALF(8);
        packet->normal[1] = HALF(8);
        packet->normal[2] = HALF(8);
        packet->normal[3] = HALF(8);
        return 20;
    case 0x38000508: /* Gouraud quad */
        if (GetGraphDebug() == 2) {
            printf(D_80015EC8);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 4);
        COPY_COLOR(2, 4);
        COPY_COLOR(3, 4);
        packet->vertex[0] = HALF(10);
        packet->vertex[1] = HALF(14);
        packet->vertex[2] = HALF(18);
        packet->vertex[3] = HALF(22);
        packet->normal[0] = HALF(8);
        packet->normal[1] = HALF(12);
        packet->normal[2] = HALF(16);
        packet->normal[3] = HALF(20);
        return 24;
    case 0x2C000709: /* Flat textured quad */
        if (GetGraphDebug() == 2) {
            printf(D_80015ED0);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        COPY_UV(3, 16);
        packet->vertex[0] = HALF(22);
        packet->vertex[1] = HALF(24);
        packet->vertex[2] = HALF(26);
        packet->vertex[3] = HALF(28);
        packet->normal[0] = HALF(20);
        packet->normal[1] = HALF(20);
        packet->normal[2] = HALF(20);
        packet->normal[3] = HALF(20);
        return 32;
    case 0x3C00080C: /* Gouraud textured quad */
        if (GetGraphDebug() == 2) {
            printf(D_80015ED8);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        COPY_UV(3, 16);
        packet->vertex[0] = HALF(22);
        packet->vertex[1] = HALF(26);
        packet->vertex[2] = HALF(30);
        packet->vertex[3] = HALF(34);
        packet->normal[0] = HALF(20);
        packet->normal[1] = HALF(24);
        packet->normal[2] = HALF(28);
        packet->normal[3] = HALF(32);
        return 36;
    case 0x29010305: /* Flat quad, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EE0);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 4);
        COPY_COLOR(2, 4);
        COPY_COLOR(3, 4);
        packet->vertex[0] = HALF(8);
        packet->vertex[1] = HALF(10);
        packet->vertex[2] = HALF(12);
        packet->vertex[3] = HALF(14);
        return 16;
    case 0x39010608: /* Gouraud quad, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EE4);
        }
        COPY_COLOR(0, 4);
        COPY_COLOR(1, 8);
        COPY_COLOR(2, 12);
        COPY_COLOR(3, 16);
        packet->vertex[0] = HALF(20);
        packet->vertex[1] = HALF(22);
        packet->vertex[2] = HALF(24);
        packet->vertex[3] = HALF(26);
        return 28;
    case 0x2D010709: /* Flat textured quad, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EE8);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        COPY_UV(3, 16);
        COPY_COLOR(0, 20);
        COPY_COLOR(1, 20);
        COPY_COLOR(2, 20);
        COPY_COLOR(3, 20);
        packet->vertex[0] = HALF(24);
        packet->vertex[1] = HALF(26);
        packet->vertex[2] = HALF(28);
        packet->vertex[3] = HALF(30);
        return 32;
    case 0x3D010A0C: /* Gouraud textured quad, unlit */
        if (GetGraphDebug() == 2) {
            printf(D_80015EF0);
        }
        packet->page = HALF(10);
        packet->clut = HALF(6);
        COPY_UV(0, 4);
        COPY_UV(1, 8);
        COPY_UV(2, 12);
        COPY_UV(3, 16);
        packet->vertex[0] = HALF(36);
        packet->vertex[1] = HALF(38);
        packet->vertex[2] = HALF(40);
        packet->vertex[3] = HALF(42);
        COPY_COLOR(0, 20);
        COPY_COLOR(1, 24);
        COPY_COLOR(2, 28);
        COPY_COLOR(3, 32);
        return 44;
    default:
        printf(D_80015EF8, packet->header & ~0x02000000);
        return -1;
    }
}

#undef COPY_UV
#undef COPY_COLOR
#undef HALF
