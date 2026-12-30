#ifndef GUARD_ENGINE_4A710_H
#define GUARD_ENGINE_4A710_H

#include "global.h"

// Glyph decompression and width lookup for the game's fonts, and string helpers.

#define CHAR_SPACE               0x00
#define CHAR_QUESTION_MARK       0xAC

#define DYNAMIC_PLACEHOLDER_COUNT 8

enum
{
    STR_CONV_LEFT_ALIGN,
    STR_CONV_RIGHT_ALIGN,
    STR_CONV_LEADING_ZEROS
};

typedef u8 *(*PlaceholderFunc)(void);

extern u8 gUnk_02035FDC[];                                          // 0x02035FDC
extern const u8 *gUnk_02035FE8[DYNAMIC_PLACEHOLDER_COUNT];          // 0x02035FE8
extern const u16 gUnk_082CB924[];                                   // 0x082CB924
extern const u8 gUnk_082CF924[];                                    // 0x082CF924  Glyph widths
extern const u16 gUnk_082CFA24[];                                   // 0x082CFA24
extern const u16 gUnk_082D3A24[];                                   // 0x082D3A24
extern const u8 gUnk_082D7A24[];                                    // 0x082D7A24  Glyph widths
extern const u16 gUnk_082D7B24[];                                   // 0x082D7B24
extern const u16 gUnk_082DBB24[];                                   // 0x082DBB24
extern const u8 gUnk_082E3B24[];                                    // 0x082E3B24  Glyph widths
extern const u16 gUnk_082E3C3C[];                                   // 0x082E3C3C
extern const u8 gUnk_082EBC3C[];                                    // 0x082EBC3C  Glyph widths
extern const s32 gUnk_082EBD54[];                                   // 0x082EBD54  Powers of ten
extern const u8 gUnk_082EBD7C[];                                    // 0x082EBD7C  Digit characters
extern const u8 gUnk_082EBD8C[];                                    // 0x082EBD8C  Empty string
extern const PlaceholderFunc gUnk_082EBD90[];                       // 0x082EBD90

// Glyphs
void Sub_0804A710(u16 glyph);
u8 Sub_0804A77C(void);
void Sub_0804A780(u16 glyph);
u8 Sub_0804A7CC(void);
void Sub_0804A7D0(u16 glyph);
u8 Sub_0804A874(u16 glyph);
void Sub_0804A894(u16 glyph);
u8 Sub_0804A930(void);
void Sub_0804A934(u16 glyph);
u8 Sub_0804A9D8(u16 glyph);
void Sub_0804A9F8(u16 glyph);
u8 Sub_0804AA9C(u16 glyph);

// Strings. The functions that build a string return its end.
u8 *Sub_0804AABC(u8 *dest, const u8 *src);
u8 *Sub_0804AADC(u8 *dest, const u8 *src);
u8 *Sub_0804AAF4(u8 *dest, const u8 *src, u8 n);
u8 *Sub_0804AB24(u8 *dest, const u8 *src, u8 n);
u16 Sub_0804AB40(const u8 *str);
s32 Sub_0804AB60(const u8 *a, const u8 *b);
s32 Sub_0804AB84(const u8 *a, const u8 *b, u32 n);
u8 *Sub_0804ABB0(u8 *dest, s32 value, s32 mode, u8 n);
u8 *Sub_0804AC50(u8 *dest, s32 value, s32 mode, u8 n);
u8 *Sub_0804AD04(u8 *dest, const u8 *src);
u8 *Sub_0804ADF0(void);
u8 *Sub_0804ADF8(void);
u8 *Sub_0804AE00(void);
u8 *Sub_0804AE08(void);
const u8 *Sub_0804AE10(u32 id);
u8 *Sub_0804AE34(u8 *dest, u8 c, u16 n);
u8 *Sub_0804AE60(u8 *dest, const u8 *src, u8 c, u16 n);
u8 *Sub_0804AEB4(u8 *dest, u16 n);
u8 *Sub_0804AEC4(u8 *dest, const u8 *src, u32 n);
u32 Sub_0804AF04(const u8 *str);
u8 *Sub_0804AF24(u8 *dest, u32 colorType, u8 color);

// Dynamic placeholders
void Sub_0804AF60(void);
void Sub_0804AF7C(u8 id, const u8 *str);
u8 *Sub_0804AF98(u8 *dest, const u8 *src);
const u8 *Sub_0804AFE4(u8 id);

#endif // GUARD_ENGINE_4A710_H
