#include "engine_4a710.h"
#include "engine_1a004.h"
#include "text.h"

#define TEXT_COLOR_BACKGROUND 2

#define GLYPH_PIXELS_SIZE 0x80

// The font graphics hold 16 columns of 8x16 pixel glyphs, or 8 columns of
// 16x16 pixel ones, as 2bpp tiles.
#define GLYPH_ROW_SIZE (16 * 8)
#define NARROW_GLYPH(font, glyph) ((font) + ((glyph) >> 4) * (GLYPH_ROW_SIZE * 2) + ((glyph) & 0xF) * 8)
#define WIDE_GLYPH(font, glyph)   ((font) + ((glyph) >> 3) * (GLYPH_ROW_SIZE * 2) + ((glyph) & 7) * 16)

// ------------------------------------------------------------------- Glyphs

// 0x0804A710
void Sub_0804A710(u16 glyph)
{
    const u16 *src = NARROW_GLYPH(gUnk_082CB924, glyph);

    Text_DecompressGlyphTile(src, (u16 *)gGlyph.tiles[0]);
    Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE, (u16 *)gGlyph.tiles[2]);
    if (glyph == 0)
    {
        gGlyph.width = 2;
    }
    else
    {
        gGlyph.width = gUnk_082CF924[glyph];
    }
    gGlyph.height = 12;
}

// 0x0804A77C
u8 Sub_0804A77C(void)
{
    return 2;
}

// 0x0804A780
void Sub_0804A780(u16 glyph)
{
    const u16 *src = NARROW_GLYPH(gUnk_082CFA24, glyph);

    Text_DecompressGlyphTile(src, (u16 *)gGlyph.tiles[0]);
    Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE, (u16 *)gGlyph.tiles[2]);
    gGlyph.width = 8;
    gGlyph.height = 16;
}

// 0x0804A7CC
u8 Sub_0804A7CC(void)
{
    return 8;
}

// 0x0804A7D0
void Sub_0804A7D0(u16 glyph)
{
    const u16 *src;
    s32 i;

    if (glyph == 0)
    {
        u8 color = Text_GetColor(TEXT_COLOR_BACKGROUND);

        for (i = 0; i < GLYPH_PIXELS_SIZE; i++)
        {
            ((u8 *)gGlyph.tiles)[i] = color | (color << 4);
            gGlyph.width = 4;
            gGlyph.height = 12;
        }
    }
    else
    {
        src = WIDE_GLYPH(gUnk_082D3A24, glyph);
        Text_DecompressGlyphTile(src, (u16 *)gGlyph.tiles[0]);
        Text_DecompressGlyphTile(src + 8, (u16 *)gGlyph.tiles[1]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE, (u16 *)gGlyph.tiles[2]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE + 8, (u16 *)gGlyph.tiles[3]);
        gGlyph.width = gUnk_082D7A24[glyph];
        gGlyph.height = 12;
    }
}

// 0x0804A874
u8 Sub_0804A874(u16 glyph)
{
    if (glyph == 0)
    {
        return 4;
    }
    return gUnk_082D7A24[glyph];
}

// 0x0804A894
void Sub_0804A894(u16 glyph)
{
    const u16 *src;
    s32 i;

    if (glyph == 0)
    {
        u8 color = Text_GetColor(TEXT_COLOR_BACKGROUND);

        for (i = 0; i < GLYPH_PIXELS_SIZE; i++)
        {
            ((u8 *)gGlyph.tiles)[i] = color | (color << 4);
            gGlyph.width = 10;
            gGlyph.height = 12;
        }
    }
    else
    {
        src = WIDE_GLYPH(gUnk_082D7B24, glyph);
        Text_DecompressGlyphTile(src, (u16 *)gGlyph.tiles[0]);
        Text_DecompressGlyphTile(src + 8, (u16 *)gGlyph.tiles[1]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE, (u16 *)gGlyph.tiles[2]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE + 8, (u16 *)gGlyph.tiles[3]);
        gGlyph.width = 10;
        gGlyph.height = 12;
    }
}

// 0x0804A930
u8 Sub_0804A930(void)
{
    return 10;
}

// 0x0804A934
void Sub_0804A934(u16 glyph)
{
    const u16 *src;
    s32 i;

    if (glyph == 0)
    {
        u8 color = Text_GetColor(TEXT_COLOR_BACKGROUND);

        for (i = 0; i < GLYPH_PIXELS_SIZE; i++)
        {
            ((u8 *)gGlyph.tiles)[i] = color | (color << 4);
            gGlyph.width = 10;
            gGlyph.height = 12;
        }
    }
    else
    {
        src = WIDE_GLYPH(gUnk_082DBB24, glyph);
        Text_DecompressGlyphTile(src, (u16 *)gGlyph.tiles[0]);
        Text_DecompressGlyphTile(src + 8, (u16 *)gGlyph.tiles[1]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE, (u16 *)gGlyph.tiles[2]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE + 8, (u16 *)gGlyph.tiles[3]);
        gGlyph.width = gUnk_082E3B24[glyph];
        gGlyph.height = 12;
    }
}

// 0x0804A9D8
u8 Sub_0804A9D8(u16 glyph)
{
    if (glyph == 0)
    {
        return 10;
    }
    return gUnk_082E3B24[glyph];
}

// 0x0804A9F8
void Sub_0804A9F8(u16 glyph)
{
    const u16 *src;
    s32 i;

    if (glyph == 0)
    {
        u8 color = Text_GetColor(TEXT_COLOR_BACKGROUND);

        for (i = 0; i < GLYPH_PIXELS_SIZE; i++)
        {
            ((u8 *)gGlyph.tiles)[i] = color | (color << 4);
            gGlyph.width = 10;
            gGlyph.height = 12;
        }
    }
    else
    {
        src = WIDE_GLYPH(gUnk_082E3C3C, glyph);
        Text_DecompressGlyphTile(src, (u16 *)gGlyph.tiles[0]);
        Text_DecompressGlyphTile(src + 8, (u16 *)gGlyph.tiles[1]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE, (u16 *)gGlyph.tiles[2]);
        Text_DecompressGlyphTile(src + GLYPH_ROW_SIZE + 8, (u16 *)gGlyph.tiles[3]);
        gGlyph.width = gUnk_082EBC3C[glyph];
        gGlyph.height = 12;
    }
}

// 0x0804AA9C
u8 Sub_0804AA9C(u16 glyph)
{
    if (glyph == 0)
    {
        return 10;
    }
    return gUnk_082EBC3C[glyph];
}

// ------------------------------------------------------------------ Strings

// 0x0804AABC
u8 *Sub_0804AABC(u8 *dest, const u8 *src)
{
    while (*src != TEXT_STRING_END)
    {
        *dest = *src;
        dest++;
        src++;
    }
    *dest = TEXT_STRING_END;
    return dest;
}

// 0x0804AADC
// Appends src to dest.
u8 *Sub_0804AADC(u8 *dest, const u8 *src)
{
    while (*dest != TEXT_STRING_END)
    {
        dest++;
    }
    return Sub_0804AABC(dest, src);
}

// 0x0804AAF4
// Copies n characters without terminating the string.
u8 *Sub_0804AAF4(u8 *dest, const u8 *src, u8 n)
{
    u16 i;

    for (i = 0; i < n; i++)
    {
        dest[i] = src[i];
    }
    return &dest[n];
}

// 0x0804AB24
u8 *Sub_0804AB24(u8 *dest, const u8 *src, u8 n)
{
    while (*dest != TEXT_STRING_END)
    {
        dest++;
    }
    return Sub_0804AAF4(dest, src, n);
}

// 0x0804AB40
u16 Sub_0804AB40(const u8 *str)
{
    u16 length = 0;

    while (str[length] != TEXT_STRING_END)
    {
        length++;
    }
    return length;
}

// 0x0804AB60
s32 Sub_0804AB60(const u8 *a, const u8 *b)
{
    while (*a == *b)
    {
        if (*a == TEXT_STRING_END)
        {
            return 0;
        }
        a++;
        b++;
    }
    return *a - *b;
}

// 0x0804AB84
s32 Sub_0804AB84(const u8 *a, const u8 *b, u32 n)
{
    while (*a == *b)
    {
        if (*a == TEXT_STRING_END)
        {
            return 0;
        }
        a++;
        b++;
        if (--n == 0)
        {
            return 0;
        }
    }
    return *a - *b;
}

// 0x0804ABB0
// Writes value as a decimal number of up to n digits.
u8 *Sub_0804ABB0(u8 *dest, s32 value, s32 mode, u8 n)
{
    enum { WAITING_FOR_NONZERO_DIGIT, WRITING_DIGITS, WRITING_SPACES } state;
    s32 powerOfTen;
    s32 largestPowerOfTen = gUnk_082EBD54[n - 1];

    state = WAITING_FOR_NONZERO_DIGIT;
    if (mode == STR_CONV_RIGHT_ALIGN)
    {
        state = WRITING_SPACES;
    }
    if (mode == STR_CONV_LEADING_ZEROS)
    {
        state = WRITING_DIGITS;
    }

    for (powerOfTen = largestPowerOfTen; powerOfTen > 0; powerOfTen /= 10)
    {
        u8 c;
        u8 *out;
        u16 digit = value / powerOfTen;
        s32 remainder = value - powerOfTen * digit;

        if (state == WRITING_DIGITS)
        {
            out = dest++;
            if (digit <= 9)
            {
                c = gUnk_082EBD7C[digit];
            }
            else
            {
                c = CHAR_QUESTION_MARK;
            }
            *out = c;
        }
        else if (digit != 0 || powerOfTen == 1)
        {
            state = WRITING_DIGITS;
            out = dest++;
            if (digit <= 9)
            {
                c = gUnk_082EBD7C[digit];
            }
            else
            {
                c = CHAR_QUESTION_MARK;
            }
            *out = c;
        }
        else if (state == WRITING_SPACES)
        {
            *dest++ = CHAR_SPACE;
        }
        value = remainder;
    }

    *dest = TEXT_STRING_END;
    return dest;
}

// 0x0804AC50
// Writes value as a hexadecimal number of up to n digits.
u8 *Sub_0804AC50(u8 *dest, s32 value, s32 mode, u8 n)
{
    enum { WAITING_FOR_NONZERO_DIGIT, WRITING_DIGITS, WRITING_SPACES } state;
    u8 i;
    s32 powerOfSixteen;
    s32 largestPowerOfSixteen = 1;

    for (i = 1; i < n; i++)
    {
        largestPowerOfSixteen *= 16;
    }

    state = WAITING_FOR_NONZERO_DIGIT;
    if (mode == STR_CONV_RIGHT_ALIGN)
    {
        state = WRITING_SPACES;
    }
    if (mode == STR_CONV_LEADING_ZEROS)
    {
        state = WRITING_DIGITS;
    }

    for (powerOfSixteen = largestPowerOfSixteen; powerOfSixteen > 0; powerOfSixteen /= 16)
    {
        u8 c;
        u8 *out;
        u32 digit = value / powerOfSixteen;
        s32 remainder = value % powerOfSixteen;

        if (state == WRITING_DIGITS)
        {
            out = dest++;
            if (digit <= 0xF)
            {
                c = gUnk_082EBD7C[digit];
            }
            else
            {
                c = CHAR_QUESTION_MARK;
            }
            *out = c;
        }
        else if (digit != 0 || powerOfSixteen == 1)
        {
            state = WRITING_DIGITS;
            out = dest++;
            if (digit <= 0xF)
            {
                c = gUnk_082EBD7C[digit];
            }
            else
            {
                c = CHAR_QUESTION_MARK;
            }
            *out = c;
        }
        else if (state == WRITING_SPACES)
        {
            *dest++ = CHAR_SPACE;
        }
        value = remainder;
    }

    *dest = TEXT_STRING_END;
    return dest;
}

// 0x0804AD04
// Copies src to dest with the placeholders filled in.
u8 *Sub_0804AD04(u8 *dest, const u8 *src)
{
    for (;;)
    {
        u8 c = *src++;
        u8 placeholderId;
        const u8 *expanded;

        switch (c)
        {
        case TEXT_PLACEHOLDER:
            placeholderId = *src++;
            expanded = Sub_0804AE10(placeholderId);
            dest = Sub_0804AD04(dest, expanded);
            break;
        case TEXT_CONTROL:
            *dest++ = c;
            c = *src++;
            *dest++ = c;

            switch (c)
            {
            case TEXT_CTRL_RESET_FONT:
            case TEXT_CTRL_WAIT_KEY:
            case TEXT_CTRL_FILL_WINDOW:
            case TEXT_CTRL_FONT_SET_A:
            case TEXT_CTRL_FONT_SET_B:
            case TEXT_CTRL_PAUSE_MUSIC:
            case TEXT_CTRL_RESUME_MUSIC:
                break;
            case TEXT_CTRL_ALL_COLORS:
                *dest++ = *src++;
                // fall through
            case TEXT_CTRL_PLAY_MUSIC:
                *dest++ = *src++;
                // fall through
            default:
                *dest++ = *src++;
            }
            break;
        case TEXT_STRING_END:
            *dest = TEXT_STRING_END;
            return dest;
        case TEXT_PROMPT_SCROLL:
        case TEXT_PROMPT_CLEAR:
        case TEXT_NEWLINE:
        default:
            *dest++ = c;
        }
    }
}

// 0x0804ADF0
u8 *Sub_0804ADF0(void)
{
    return gUnk_02035FDC;
}

// 0x0804ADF8
u8 *Sub_0804ADF8(void)
{
    return gStringVar1;
}

// 0x0804AE00
u8 *Sub_0804AE00(void)
{
    return gStringVar2;
}

// 0x0804AE08
u8 *Sub_0804AE08(void)
{
    return gStringVar3;
}

// 0x0804AE10
const u8 *Sub_0804AE10(u32 id)
{
    if (id >= 4)
    {
        return gUnk_082EBD8C;
    }
    return gUnk_082EBD90[id]();
}

// 0x0804AE34
u8 *Sub_0804AE34(u8 *dest, u8 c, u16 n)
{
    u16 i;

    for (i = 0; i < n; i++)
    {
        *dest++ = c;
    }
    *dest = TEXT_STRING_END;
    return dest;
}

// 0x0804AE60
// Copies src and pads it with c to a length of n.
u8 *Sub_0804AE60(u8 *dest, const u8 *src, u8 c, u16 n)
{
    while (*src != TEXT_STRING_END)
    {
        *dest++ = *src++;
        if (n)
        {
            n--;
        }
    }

    n--;
    while (n != (u16)-1)
    {
        *dest++ = c;
        n--;
    }
    *dest = TEXT_STRING_END;
    return dest;
}

// 0x0804AEB4
u8 *Sub_0804AEB4(u8 *dest, u16 n)
{
    return Sub_0804AE34(dest, TEXT_STRING_END, n);
}

// 0x0804AEC4
// Copies up to n characters, some of which take two bytes.
u8 *Sub_0804AEC4(u8 *dest, const u8 *src, u32 n)
{
    u32 i;

    for (i = n - 1; i != (u32)-1; i--)
    {
        if (*src == TEXT_STRING_END)
        {
            break;
        }
        *dest++ = *src++;
        if (*(src - 1) == TEXT_EXTRA_SYMBOL)
        {
            *dest++ = *src++;
        }
    }
    *dest = TEXT_STRING_END;
    return dest;
}

// 0x0804AF04
u32 Sub_0804AF04(const u8 *str)
{
    u32 length = 0;

    while (*str != TEXT_STRING_END)
    {
        if (*str == TEXT_EXTRA_SYMBOL)
        {
            str++;
        }
        str++;
        length++;
    }
    return length;
}

// 0x0804AF24
u8 *Sub_0804AF24(u8 *dest, u32 colorType, u8 color)
{
    *dest = TEXT_CONTROL;
    dest++;

    switch (colorType)
    {
    case 0:
        *dest = TEXT_CTRL_FG_COLOR;
        dest++;
        break;
    case 1:
        *dest = TEXT_CTRL_SHADOW_COLOR;
        dest++;
        break;
    case 2:
        *dest = TEXT_CTRL_BG_COLOR;
        dest++;
        break;
    }

    *dest = color;
    dest++;
    *dest = TEXT_STRING_END;
    return dest;
}

// ----------------------------------------------------- Dynamic placeholders

// 0x0804AF60
void Sub_0804AF60(void)
{
    s32 i;

    for (i = 0; i < DYNAMIC_PLACEHOLDER_COUNT; i++)
    {
        gUnk_02035FE8[i] = NULL;
    }
}

// 0x0804AF7C
void Sub_0804AF7C(u8 id, const u8 *str)
{
    if (id < DYNAMIC_PLACEHOLDER_COUNT)
    {
        gUnk_02035FE8[id] = str;
    }
}

// 0x0804AF98
u8 *Sub_0804AF98(u8 *dest, const u8 *src)
{
    while (*src != TEXT_STRING_END)
    {
        if (*src != TEXT_DYNAMIC)
        {
            *dest++ = *src++;
        }
        else
        {
            src++;
            if (gUnk_02035FE8[*src] != NULL)
            {
                dest = Sub_0804AABC(dest, gUnk_02035FE8[*src]);
            }
            src++;
        }
    }
    *dest = TEXT_STRING_END;
    return dest;
}

// 0x0804AFE4
const u8 *Sub_0804AFE4(u8 id)
{
    return gUnk_02035FE8[id];
}
