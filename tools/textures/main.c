/*
 * bo2-textures: Burnout 2's textures made larger ahead of playing (the toolkit's
 * tools/texture_upscale/prebuild.h). All are DXT1 or DXT5, uncompressed on the disc,
 * in one of two forms of RenderWare's:
 *
 * Stored, in the .dic of Frontend (texture dictionaries) and default.xbe, the texels right
 * after the header:
 *    +0  filter and addressing      +4  name[32]      +36  name of its mask[32]
 *   +68  0x500 (raster format)     +72  1 with alpha
 *   +76  width, height (16 bits)   +80  bits, levels, 4 (a texture), compression (bytes)
 *   +84  bytes of its texels       +88  texels
 *
 * As in memory, in the .pss of trackpss (tracks), Traffic/Traffic.TRA and the .RCF and
 * .RCX of Racecars: the file is an image of the memory it is read to, its pointers for a
 * fixed address (0 in a car's). A raster's first word points at itself, which gives it:
 *    +0  this raster               +12  width, height, bits (32 bits each)
 *   +32  4 (a texture), ...        +52  its extension, always the raster + 80
 *   +68  FF, compression, 1 with alpha, 1 (bytes)      +72  levels
 *   +80  a D3D texture whose header the title fills in: 0, its texels, 0, 0, 0
 *
 * Compression is the low byte of the D3D format: 0x0C is DXT1, 0x0F is DXT5. The tracks'
 * .psw, .p2w, .bgd and .bcd (geometry, race data) and the .rws (sound) hold no textures.
 */
#include <string.h>

#include "files.h"
#include "prebuild.h"

#define DXT1 0x0Cu
#define DXT5 0x0Fu
#define STORED_HEADER 88
#define RASTER_HEADER 100

/* 0 for what no texture here is. */
static uint32_t format_word(uint32_t compression, uint32_t width, uint32_t height, uint32_t levels)
{
    if ((compression != DXT1 && compression != DXT5) || width < 2 || height < 2)
        return 0;
    return texture_format(compression, levels, width, height);
}

static size_t texel_bytes(uint32_t compression, uint32_t width, uint32_t height, uint32_t levels)
{
    size_t bytes = 0;

    for (; levels; levels--, width = width > 1 ? width / 2 : 1, height = height > 1 ? height / 2 : 1)
        bytes += texture_level_bytes(compression, width, height);
    return bytes;
}

static void stored(const uint8_t *file, size_t bytes, size_t at)
{
    uint32_t kind, width, height, levels, format;

    if (bytes - at < STORED_HEADER || word_at(file + at + 68) != 0x500 || word_at(file + at + 72) > 1)
        return;
    kind = word_at(file + at + 80);
    width = word_at(file + at + 76) & 0xFFFF;
    height = word_at(file + at + 76) >> 16;
    levels = kind >> 8 & 0xFF;
    format = (kind >> 16 & 0xFF) == 4 ? format_word(kind >> 24, width, height, levels) : 0;
    if (format && word_at(file + at + 84) == texel_bytes(kind >> 24, width, height, levels))
        prebuild_texture(format, at + STORED_HEADER, PREBUILD_NO_PALETTE);
}

static void in_memory(const uint8_t *file, size_t bytes, size_t at)
{
    uint32_t self, texels, kind, format;

    if (bytes - at < RASTER_HEADER)
        return;
    self = word_at(file + at);
    if (!self || self < at || word_at(file + at + 52) != self + 80 || (word_at(file + at + 32) & 0xFF) != 4 ||
        word_at(file + at + 80) || word_at(file + at + 88) || word_at(file + at + 92) || word_at(file + at + 96))
        return;
    kind = word_at(file + at + 68);
    format = (kind & 0xFF) == 0xFF ? format_word(kind >> 8 & 0xFF, word_at(file + at + 12),
                                                 word_at(file + at + 16), word_at(file + at + 72)) : 0;
    texels = word_at(file + at + 84);
    if (format && texels >= self - at)
        prebuild_texture(format, texels - (self - at), PREBUILD_NO_PALETTE);
}

static void look(const uint8_t *file, size_t bytes)
{
    size_t at;

    for (at = 0; at < bytes && bytes - at >= STORED_HEADER; at += 4) {
        stored(file, bytes, at);
        in_memory(file, bytes, at);
    }
}

int main(void)
{
    static const char *const skip[] = { ".rws", ".wma", ".psw", ".p2w", ".bgd", ".bcd",
                                        "dashupdate.xbe", "update.xbe", NULL };

    return prebuild_main("Burnout 2", skip, NULL, look);
}
