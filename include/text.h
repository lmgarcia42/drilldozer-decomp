#ifndef GUARD_TEXT_H
#define GUARD_TEXT_H

#include "global.h"

#define TEXT_PRINTER_COUNT 32

// Both of these render the whole string at once; TEXT_SPEED_NO_COPY also
// leaves copying the window to VRAM to the caller.
#define TEXT_SPEED_INSTANT 0
#define TEXT_SPEED_NO_COPY 0xFF

// Return values of a FontFunc
enum
{
    TEXT_RENDER_PRINT,          // copy the window to VRAM and run the callback
    TEXT_RENDER_FINISH,         // done, free the printer
    TEXT_RENDER_REPEAT,         // call the font function again right away
    TEXT_RENDER_UPDATE          // only run the callback
};

struct TextPrinterTemplate
{
    /* 0x00 */ const u8 *currentChar;
    /* 0x04 */ u8 windowId;
    /* 0x05 */ u8 fontId;
    /* 0x06 */ u8 x;
    /* 0x07 */ u8 y;
    /* 0x08 */ u8 currentX;
    /* 0x09 */ u8 currentY;
    /* 0x0A */ u8 letterSpacing;
    /* 0x0B */ u8 lineSpacing;
    /* 0x0C */ u8 unk0C_0:4;
               u8 fgColor:4;
    /* 0x0D */ u8 bgColor:4;
               u8 shadowColor:4;
};

typedef void (*TextPrinterCallback)(struct TextPrinterTemplate *template, u16 renderResult);

struct TextPrinter
{
    /* 0x00 */ struct TextPrinterTemplate template;
    /* 0x10 */ TextPrinterCallback callback;
    /* 0x14 */ u8 fontState[7];
    /* 0x1B */ u8 active;
    /* 0x1C */ u8 state;
    /* 0x1D */ u8 textSpeed;
    /* 0x1E */ u8 delayCounter;
    /* 0x1F */ u8 scrollDistance;
};

typedef u16 (*FontFunc)(struct TextPrinter *printer);

struct Font
{
    /* 0x00 */ FontFunc func;
    /* 0x04 */ u8 maxLetterWidth;
    /* 0x05 */ u8 maxLetterHeight;
    /* 0x06 */ u8 letterSpacing;
    /* 0x07 */ u8 lineSpacing;
    /* 0x08 */ u8 unk08_0:4;
               u8 fgColor:4;
    /* 0x09 */ u8 bgColor:4;
               u8 shadowColor:4;
};

// The glyph being drawn, as up to four decompressed 4bpp tiles:
// top left, top right, bottom left, bottom right.
struct Glyph
{
    /* 0x00 */ u32 tiles[4][8];
    /* 0x80 */ u8 width;
    /* 0x81 */ u8 height;
};

extern struct TextPrinter gTempTextPrinter;                  // 0x02021428
extern struct TextPrinter gTextPrinters[TEXT_PRINTER_COUNT]; // 0x02021448
extern u16 gGlyphRowColors[81];                              // 0x03000978
extern u16 gTextBgColor;                                     // 0x03000A1A
extern u16 gTextFgColor;                                     // 0x03000A1C
extern u16 gTextShadowColor;                                 // 0x03000A1E
extern const struct Font *gFonts;                            // 0x03005380
extern struct Glyph gGlyph;                                  // 0x03005390

void Text_SetFonts(const struct Font *fonts);
void Text_DeactivateAllPrinters(void);
u16 Text_Print(u8 windowId, u8 fontId, const u8 *str, u8 x, u8 y, u8 speed, TextPrinterCallback callback);
bool32 Text_AddPrinter(const struct TextPrinterTemplate *template, u8 speed, TextPrinterCallback callback);
void Text_RunPrinters(void);
u8 Text_IsPrinterActive(u8 id);
u32 Text_RenderFont(struct TextPrinter *printer);
void Text_SetColors(u8 fgColor, u8 bgColor, u8 shadowColor);
void Text_SaveColors(u8 *fgColor, u8 *bgColor, u8 *shadowColor);
void Text_RestoreColors(const u8 *fgColor, const u8 *bgColor, const u8 *shadowColor);
void Text_DecompressGlyphTile(const u16 *src, u16 *dest);
u8 Text_GetColor(u8 colorType);
void Text_DrawGlyph(struct TextPrinter *printer);
void Text_DrawGlyphToBuffer(u8 *buffer, u16 x, u16 y, u16 bufferWidth, u16 bufferHeight);

#endif // GUARD_TEXT_H
