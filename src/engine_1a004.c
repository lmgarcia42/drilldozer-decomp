#include "engine_1a004.h"
#include "window.h"
#include "math_rng.h"
#include "sprite_core.h"

#define KEY_A                 0x0001
#define KEY_B                 0x0002

#define SOUND_TEXT_ADVANCE    296
#define SOUND_PLAYER_HIT      111
#define SOUND_PLAYER_HIT_ALT  22
#define SOUND_ENEMY_DEATH     290
#define SOUND_ENEMY_DEATH_ALT 291

#define TEXT_AUTO_DELAY       120
#define TEXT_ARROW_WIDTH      10
#define TEXT_ARROW_HEIGHT     12

#define DRILL_GEAR_NONE       3
#define DRILL_SIDE_NONE       2

#define PLAYER_EVENT_DRILL_HIT   8
#define PLAYER_EVENT_DRILL_KILL  16

#define CPU_SET_32BIT 0x04000000
#define CPU_SET_FILL  0x01000000
#define CpuFill32(value, dest, size)                                               \
{                                                                                  \
    vu32 tmp = (value);                                                            \
    CpuSet((void *)&tmp, dest, CPU_SET_FILL | CPU_SET_32BIT | ((size) / 4));       \
}

extern void CpuSet(const void *src, void *dst, u32 control);        // 0x080F86FC

extern void Sub_0800F96C(struct GameState *gs, struct MapRect *out);                // Screen rectangle
extern bool32 Sub_0800DDD4(struct GameState *gs, const struct MapRect *rect);
extern bool32 Sub_0800DE38(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0801174C(struct GameState *gs, s16 *x, s16 *y);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);              // Player position
extern void Sub_080117FC(struct GameState *gs, u32 events);
extern void Sub_08011A84(struct GameState *gs, const struct MapRect *rect);
extern void Sub_08011E90(u8 index);
extern bool8 Sub_08011EB0(u8 index);
extern void Sub_08011F10(u8 index);
extern void Sub_08011F50(u8 index);
extern void Sub_08012568(u8 index, s16 hitPoints);
extern s16 Sub_08012588(u8 index);
extern void Sub_08012710(struct GameState *gs, u8 index, struct EnemySpawn *out);
extern void Sub_08012784(u16 roomId);
extern u32 Sub_08012810(u32 paletteId);
extern u32 Sub_080128C8(u32 paletteId);
extern bool32 Sub_0801293C(u16 type);
extern bool32 Sub_08012A00(s32 type);
extern const struct EnemyType *Sub_08012A58(s32 type);
extern void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y);
extern void Sub_08012BE4(struct MapRect *rect, s16 dx, s16 dy);                     // Move rectangle
extern u32 Sub_08012CF8(u32 direction);                                             // Opposite direction
extern bool32 Sub_08012D40(const struct MapRect *rect, const struct MapOffset *point);
extern bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
extern u32 Sub_0800CFA0(struct GameState *gs, s16 x, s16 y);                        // Solid block
extern void Sub_08011CE4(s32 *speed, u16 *timer);                                   // Gravity
extern void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom);
extern bool32 Sub_080130AC(const struct MapRect *inner, const struct MapRect *outer, s16 *dx, s16 *dy);
extern u32 Sub_080149A8(struct GameState *gs, const struct MapRect *rect, s16 *dx, s16 *dy);
extern u32 Sub_08014DC0(struct GameState *gs, s16 x, s16 y);
extern u32 Sub_0801541C(struct GameState *gs, const struct MapRect *rect, const struct EnemyVec *pos, struct EnemyVec *speed);
extern u32 Sub_08015694(struct GameState *gs, const struct MapRect *rect, const struct EnemyVec *pos, struct EnemyVec *speed);
extern u32 Sub_080156E8(struct GameState *gs, const struct MapRect *rect, const struct EnemyVec *pos, struct EnemyVec *speed);
extern u32 Sub_080159B4(struct GameState *gs, const struct MapRect *rect, const struct EnemyVec *pos, struct EnemyVec *speed);
extern s16 Sub_08015010(struct GameState *gs, u16 x, u16 y);
extern u8 Sub_08015A18(u8 fontId, u8 field);                                        // Font attribute
extern s32 Sub_080175A8(struct GameState *gs);
extern s32 Sub_080175B8(struct GameState *gs);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern s32 Sub_080176D8(struct GameState *gs);
extern s32 Sub_080176FC(struct GameState *gs);
extern void Sub_08017790(struct GameState *gs, s32 value);
extern s32 Player_GetDrillGear(struct GameState *gs);
extern void Sub_08019338(void);
extern void Sub_0801D804(struct Enemy *enemy, s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
extern void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
extern bool32 Sub_0801DE88(s32 delta);                                              // Change player energy
extern void Sub_0801E340(struct GameState *gs, struct MapOffset *pos, u16 typeId);
extern void Sub_0801EE60(struct GameState *gs, struct MapOffset *pos, u16 typeId);
extern void Sub_08029E54(u16 sound);                                                // Play sound
extern bool8 Sub_08029F68(void);                                                    // Is a sound playing
extern void Sub_0802A090(void);
extern void Sub_0802A0A0(void);
extern void Sub_0802A304(struct GameState *gs, struct MapOffset *pos, s8 side, s8 gear, u8 part);
extern void Sub_0802AF60(struct GameState *gs);
extern void Sub_0802B184(struct GameState *gs, struct MapOffset pos, s32 gear, s32 side);
extern void Sub_0802B5C8(struct GameState *gs, struct MapOffset *pos, s32 gear, u32 debris);
extern void Sub_0802B660(u32 arg);
extern u32 Sub_0802B668(struct GameState *gs, u32 debris, u32 arg);
extern void Sub_0802B8F0(struct GameState *gs);
extern void Sub_0802E57C(struct GameState *gs, struct MapRect *out);                // Player rectangle
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern void Sub_0804A710(u32 glyph);
extern void Sub_0804A780(u32 glyph);
extern void Sub_0804A7D0(u32 glyph);
extern void Sub_0804A894(u32 glyph);
extern void Sub_0804A934(u32 glyph);
extern void Sub_0804A9F8(u32 glyph);
extern const u8 *Sub_0804AFE4(u8 id);                                               // Dynamic placeholder text
extern void Sub_0806F72C(s16 x, s16 y, u32 kind);
extern void Sub_080762F8(struct GameState *gs, u32 music);                          // Play music
extern void Sub_080AD5EC(void);

// 0x0801A004
void Sub_0801A004(void)
{
    Sub_08019338();
}

#define FONT_STATE(printer) ((struct TextFontState *)(printer)->fontState)

#define DEFINE_FONT_FUNC(name, id)                              \
u16 name(struct TextPrinter *printer)                           \
{                                                               \
    struct TextFontState *state = FONT_STATE(printer);          \
                                                                \
    if (!state->fontIdSet)                                      \
    {                                                           \
        FONT_STATE(printer)->fontId = (id);                     \
        state->fontIdSet = TRUE;                                \
    }                                                           \
    return Sub_0801A414(printer);                               \
}

// 0x0801A010 (one TextPrinter font function per font)
DEFINE_FONT_FUNC(Sub_0801A010, 0)
DEFINE_FONT_FUNC(Sub_0801A044, 1)
DEFINE_FONT_FUNC(Sub_0801A07C, 2)
DEFINE_FONT_FUNC(Sub_0801A0B4, 3)
DEFINE_FONT_FUNC(Sub_0801A0EC, 4)
DEFINE_FONT_FUNC(Sub_0801A124, 5)

// 0x0801A15C (reset the "press a key" arrow)
void Sub_0801A15C(struct TextPrinter *printer)
{
    struct TextFontState *state = FONT_STATE(printer);

    if (gTextFlags.autoScroll)
    {
        state->autoDelay = 0;
    }
    else
    {
        state->arrowFrame = 0;
        state->arrowDelay = 0;
    }
}

// 0x0801A18C (animate the "press a key" arrow)
void Sub_0801A18C(struct TextPrinter *printer)
{
    struct TextFontState *state = FONT_STATE(printer);
    const u8 *tiles;

    if (!gTextFlags.autoScroll)
    {
        if (state->arrowDelay != 0)
        {
            state->arrowDelay--;
        }
        else
        {
            Window_FillPixelRect(printer->template.windowId, printer->template.bgColor << 4 | printer->template.bgColor,
                printer->template.currentX, printer->template.currentY, TEXT_ARROW_WIDTH, TEXT_ARROW_HEIGHT);

            switch (gTextFlags.altArrow)
            {
            case FALSE:
            default:
                tiles = gTextArrowTiles;
                break;
            case TRUE:
                tiles = gTextArrowAltTiles;
                break;
            }

            Window_BlitRect(printer->template.windowId, tiles, gTextArrowFrames[state->arrowFrame], 0, 128, 16,
                printer->template.currentX, printer->template.currentY, TEXT_ARROW_WIDTH, TEXT_ARROW_HEIGHT);
            Window_CopyToVram(printer->template.windowId, WINDOW_COPY_TILES);

            state->arrowDelay = 8;
            state->arrowFrame++;
        }
    }
}

// 0x0801A268 (erase the arrow)
void Sub_0801A268(struct TextPrinter *printer)
{
    Window_FillPixelRect(printer->template.windowId, printer->template.bgColor << 4 | printer->template.bgColor,
        printer->template.currentX, printer->template.currentY, TEXT_ARROW_WIDTH, TEXT_ARROW_HEIGHT);
    Window_CopyToVram(printer->template.windowId, WINDOW_COPY_TILES);
}

// 0x0801A29C (automatic text advance)
bool8 Sub_0801A29C(struct TextPrinter *printer)
{
    struct TextFontState *state = FONT_STATE(printer);

    if (state->autoDelay == TEXT_AUTO_DELAY)
    {
        return TRUE;
    }
    else
    {
        state->autoDelay++;
        return FALSE;
    }
}

// 0x0801A2B8 (wait for a key press, showing the arrow)
bool16 Sub_0801A2B8(struct TextPrinter *printer)
{
    bool8 result = FALSE;
    struct KeyState *keys = Input_GetKeyState();

    if (gTextFlags.autoScroll)
    {
        result = Sub_0801A29C(printer);
    }
    else
    {
        Sub_0801A18C(printer);
        if (keys->pressed & (KEY_A | KEY_B))
        {
            result = TRUE;
            Sub_08029E54(SOUND_TEXT_ADVANCE);
        }
    }
    return result;
}

// 0x0801A304 (wait for a key press without the arrow)
bool16 Sub_0801A304(struct TextPrinter *printer)
{
    bool8 result = FALSE;
    struct KeyState *keys = Input_GetKeyState();

    if (gTextFlags.autoScroll)
    {
        result = Sub_0801A29C(printer);
    }
    else
    {
        if (keys->pressed & (KEY_A | KEY_B))
        {
            result = TRUE;
            Sub_08029E54(SOUND_TEXT_ADVANCE);
        }
    }
    return result;
}

// 0x0801A348 (the same arrow for windows without a text printer)
void Sub_0801A348(u8 windowId, u16 x, u16 y, u8 bgColor, u8 hidden, u8 *delay, u8 *frame)
{
    const u8 *tiles;

    if (*delay != 0)
    {
        --*delay;
    }
    else
    {
        u8 fill = bgColor << 4 | bgColor;

        Window_FillPixelRect(windowId, fill, x, y, TEXT_ARROW_WIDTH, TEXT_ARROW_HEIGHT);
        if (!hidden)
        {
            switch (gTextFlags.altArrow)
            {
            case FALSE:
            default:
                tiles = gTextArrowTiles;
                break;
            case TRUE:
                tiles = gTextArrowAltTiles;
                break;
            }

            Window_BlitRect(windowId, tiles, gTextArrowFrames[*frame & 3], 0, 128, 16, x, y, TEXT_ARROW_WIDTH, TEXT_ARROW_HEIGHT);
            Window_CopyToVram(windowId, WINDOW_COPY_TILES);
            *delay = 8;
            ++*frame;
        }
    }
}

// 0x0801A414 (advance a text printer by one character)
u16 Sub_0801A414(struct TextPrinter *printer)
{
    struct KeyState *keys = Input_GetKeyState();
    struct GameState *gs = GameState_Get();
    struct TextFontState *state = FONT_STATE(printer);
    u16 ch;

    switch (printer->state)
    {
    case TEXT_STATE_CHAR:
        if ((keys->held & (KEY_A | KEY_B)) && state->spedUp)
            printer->delayCounter = 0;

        if (printer->delayCounter && printer->textSpeed)
        {
            printer->delayCounter--;
            if (gTextFlags.canSpeedUp && (keys->pressed & (KEY_A | KEY_B)))
            {
                state->spedUp = TRUE;
                printer->delayCounter = 0;
            }
            return TEXT_RENDER_UPDATE;
        }

        if (gTextFlags.autoScroll)
            printer->delayCounter = 1;
        else
            printer->delayCounter = printer->textSpeed;

        ch = *printer->template.currentChar;
        printer->template.currentChar++;

        switch (ch)
        {
        case TEXT_NEWLINE:
            printer->template.currentX = printer->template.x;
            printer->template.currentY += gFonts[printer->template.fontId].maxLetterHeight + printer->template.lineSpacing;
            return TEXT_RENDER_REPEAT;
        case TEXT_PLACEHOLDER:
            printer->template.currentChar++;
            return TEXT_RENDER_REPEAT;
        case TEXT_CONTROL:
            ch = *printer->template.currentChar;
            printer->template.currentChar++;
            switch (ch)
            {
            case TEXT_CTRL_FG_COLOR:
                printer->template.fgColor = *printer->template.currentChar;
                printer->template.currentChar++;
                Text_SetColors(printer->template.fgColor, printer->template.bgColor, printer->template.shadowColor);
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_BG_COLOR:
                printer->template.bgColor = *printer->template.currentChar;
                printer->template.currentChar++;
                Text_SetColors(printer->template.fgColor, printer->template.bgColor, printer->template.shadowColor);
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_SHADOW_COLOR:
                printer->template.shadowColor = *printer->template.currentChar;
                printer->template.currentChar++;
                Text_SetColors(printer->template.fgColor, printer->template.bgColor, printer->template.shadowColor);
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_ALL_COLORS:
                printer->template.fgColor = *printer->template.currentChar;
                printer->template.currentChar++;
                printer->template.bgColor = *printer->template.currentChar;
                printer->template.currentChar++;
                printer->template.shadowColor = *printer->template.currentChar;
                printer->template.currentChar++;
                Text_SetColors(printer->template.fgColor, printer->template.bgColor, printer->template.shadowColor);
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_PALETTE:
                printer->template.currentChar++;
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_FONT:
                state->fontId = *printer->template.currentChar;
                printer->template.currentChar++;
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_RESET_FONT:
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_PAUSE:
                printer->delayCounter = *printer->template.currentChar;
                printer->template.currentChar++;
                printer->state = TEXT_STATE_PAUSE;
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_WAIT_KEY:
                printer->state = TEXT_STATE_WAIT;
                if (gTextFlags.autoScroll)
                    state->autoDelay = 0;
                return TEXT_RENDER_UPDATE;
            case TEXT_CTRL_WAIT_SOUND:
                printer->state = TEXT_STATE_WAIT_SOUND;
                return TEXT_RENDER_UPDATE;
            case TEXT_CTRL_PLAY_MUSIC:
                ch = *printer->template.currentChar;
                printer->template.currentChar++;
                ch |= *printer->template.currentChar << 8;
                printer->template.currentChar++;
                Sub_080762F8(gs, ch);
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_PLAY_SOUND:
                ch = *printer->template.currentChar;
                printer->template.currentChar++;
                ch |= *printer->template.currentChar << 8;
                printer->template.currentChar++;
                Sub_08029E54(ch);
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_ESCAPE:
                printer->template.currentChar++;
                ch = *printer->template.currentChar;
                break;
            case TEXT_CTRL_SET_X:
                printer->template.currentX = printer->template.x + *printer->template.currentChar;
                printer->template.currentChar++;
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_SET_Y:
                printer->template.currentY = printer->template.y + *printer->template.currentChar;
                printer->template.currentChar++;
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_FILL_WINDOW:
                Window_FillPixels(printer->template.windowId, printer->template.bgColor << 4 | printer->template.bgColor);
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_PAUSE_MUSIC:
                Sub_0802A090();
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_RESUME_MUSIC:
                Sub_0802A0A0();
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_CLEAR:
            case TEXT_CTRL_SKIP:
            case TEXT_CTRL_CLEAR_TO:
            case TEXT_CTRL_MIN_SPACING:
                printer->template.currentChar++;
                return TEXT_RENDER_REPEAT;
            case TEXT_CTRL_FONT_SET_A:
            case TEXT_CTRL_FONT_SET_B:
                return TEXT_RENDER_REPEAT;
            }
            break;
        case TEXT_PROMPT_CLEAR:
            printer->state = TEXT_STATE_CLEAR;
            Sub_0801A15C(printer);
            return TEXT_RENDER_UPDATE;
        case TEXT_PROMPT_SCROLL:
            printer->state = TEXT_STATE_SCROLL_START;
            Sub_0801A15C(printer);
            return TEXT_RENDER_UPDATE;
        case TEXT_EXTRA_SYMBOL:
            ch = *printer->template.currentChar | 0x100;
            printer->template.currentChar++;
            break;
        case TEXT_ICON:
            ch = *printer->template.currentChar;
            printer->template.currentChar++;
            gGlyph.width = Sub_0801AD70(printer->template.windowId, ch, printer->template.currentX, printer->template.currentY);
            printer->template.currentX += gGlyph.width + printer->template.letterSpacing;
            return TEXT_RENDER_PRINT;
        case TEXT_STRING_END:
            return TEXT_RENDER_FINISH;
        }

        switch (state->fontId)
        {
        case 0:
            Sub_0804A710(ch);
            break;
        case 1:
            Sub_0804A780(ch);
            break;
        case 2:
            Sub_0804A7D0(ch);
            break;
        case 3:
            Sub_0804A894(ch);
            break;
        case 4:
            Sub_0804A934(ch);
            break;
        case 5:
            Sub_0804A9F8(ch);
            break;
        }

        Text_DrawGlyph(printer);
        printer->template.currentX += gGlyph.width + printer->template.letterSpacing;
        return TEXT_RENDER_PRINT;

    case TEXT_STATE_WAIT:
        if (Sub_0801A304(printer))
            printer->state = TEXT_STATE_CHAR;
        return TEXT_RENDER_UPDATE;

    case TEXT_STATE_CLEAR:
        if (Sub_0801A2B8(printer))
        {
            Window_FillPixels(printer->template.windowId, printer->template.bgColor << 4 | printer->template.bgColor);
            printer->template.currentX = printer->template.x;
            printer->template.currentY = printer->template.y;
            printer->state = TEXT_STATE_CHAR;
        }
        return TEXT_RENDER_UPDATE;

    case TEXT_STATE_SCROLL_START:
        if (Sub_0801A2B8(printer))
        {
            Sub_0801A268(printer);
            printer->scrollDistance = gFonts[printer->template.fontId].maxLetterHeight + printer->template.lineSpacing;
            printer->template.currentX = printer->template.x;
            printer->state = TEXT_STATE_SCROLL;
        }
        return TEXT_RENDER_UPDATE;

    case TEXT_STATE_SCROLL:
        if (printer->scrollDistance)
        {
            if (printer->scrollDistance < gTextScrollSpeeds[gUnk_02034C50[0]])
            {
                Window_Scroll(printer->template.windowId, 0, printer->scrollDistance, printer->template.bgColor << 4 | printer->template.bgColor);
                printer->scrollDistance = 0;
            }
            else
            {
                Window_Scroll(printer->template.windowId, 0, gTextScrollSpeeds[gUnk_02034C50[0]], printer->template.bgColor << 4 | printer->template.bgColor);
                printer->scrollDistance -= gTextScrollSpeeds[gUnk_02034C50[0]];
            }
            Window_CopyToVram(printer->template.windowId, WINDOW_COPY_TILES);
        }
        else
        {
            printer->state = TEXT_STATE_CHAR;
        }
        return TEXT_RENDER_UPDATE;

    case TEXT_STATE_WAIT_SOUND:
        if (!Sub_08029F68())
            printer->state = TEXT_STATE_CHAR;
        return TEXT_RENDER_UPDATE;

    case TEXT_STATE_PAUSE:
        if (printer->delayCounter != 0)
            printer->delayCounter--;
        else
            printer->state = TEXT_STATE_CHAR;
        return TEXT_RENDER_UPDATE;
    }

    return TEXT_RENDER_FINISH;
}

// 0x0801A8EC (width of a string in a fixed width font)
u32 Sub_0801A8EC(const u8 *str, u8 fontId, u8 letterSpacing)
{
    s32 i;
    u8 width;
    s32 ch;
    s32 ctrl;
    u8 line;
    s32 pos;
    u8 lineWidths[8];
    const u8 *strLocal;

    for (i = 0; i < 8; i++)
        lineWidths[i] = 0;

    width = 0;
    line = 0;
    strLocal = str;
    pos = 0;

    do
    {
        ch = strLocal[pos++];
        switch (ch)
        {
        case TEXT_NEWLINE:
        case TEXT_STRING_END:
            lineWidths[line] = width;
            width = 0;
            line++;
            break;
        case TEXT_CONTROL:
            ctrl = strLocal[pos++];
            switch (ctrl)
            {
            case TEXT_CTRL_ALL_COLORS:
                pos++;
                // fallthrough
            case TEXT_CTRL_PLAY_MUSIC:
            case TEXT_CTRL_PLAY_SOUND:
                pos++;
                // fallthrough
            case TEXT_CTRL_FG_COLOR:
            case TEXT_CTRL_BG_COLOR:
            case TEXT_CTRL_SHADOW_COLOR:
            case TEXT_CTRL_PALETTE:
            case TEXT_CTRL_FONT:
            case TEXT_CTRL_PAUSE:
            case TEXT_CTRL_ESCAPE:
            case TEXT_CTRL_SET_X:
            case TEXT_CTRL_SET_Y:
            case TEXT_CTRL_CLEAR:
            case TEXT_CTRL_SKIP:
            case TEXT_CTRL_CLEAR_TO:
            case TEXT_CTRL_MIN_SPACING:
                pos++;
                break;
            case TEXT_CTRL_RESET_FONT:
            case TEXT_CTRL_WAIT_KEY:
            case TEXT_CTRL_WAIT_SOUND:
            case TEXT_CTRL_FILL_WINDOW:
            case TEXT_CTRL_FONT_SET_A:
            case TEXT_CTRL_FONT_SET_B:
            default:
                break;
            }
            break;
        case TEXT_DYNAMIC:
        case TEXT_PLACEHOLDER:
            pos++;
            break;
        case TEXT_PROMPT_SCROLL:
        case TEXT_PROMPT_CLEAR:
            break;
        case TEXT_ICON:
        case TEXT_EXTRA_SYMBOL:
            pos++;
            // fallthrough
        default:
            width++;
            break;
        }
    } while (ch != TEXT_STRING_END);

    for (width = 0, pos = 0; pos < 8; pos++)
    {
        if (width < lineWidths[pos])
            width = lineWidths[pos];
    }

    return (u8)(Sub_08015A18(fontId, 0) + letterSpacing) * width;
}

// 0x0801AA20
GlyphWidthFunc Sub_0801AA20(u8 fontId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(gFontWidthFuncs); i++)
    {
        if (fontId == gFontWidthFuncs[i].fontId)
            return gFontWidthFuncs[i].func;
    }
    return NULL;
}

// 0x0801AA50 (width of a string's longest line)
u32 Sub_0801AA50(u8 fontId, const u8 *str, s16 letterSpacing)
{
    GlyphWidthFunc func;
    s32 spacing;
    u32 width;
    u32 lineWidth;
    const u8 *buffer;

    func = Sub_0801AA20(fontId);
    if (func == NULL)
        return 0;

    if (letterSpacing == -1)
        spacing = Sub_08015A18(fontId, 2);
    else
        spacing = letterSpacing;

    width = 0;
    lineWidth = 0;
    buffer = NULL;

    while (*str != TEXT_STRING_END)
    {
        switch (*str)
        {
        case TEXT_NEWLINE:
            if (lineWidth > width)
            {
                width = lineWidth;
                lineWidth = 0;
            }
            break;
        case TEXT_PLACEHOLDER:
            switch (*++str)
            {
            case 2:
                buffer = gStringVar1;
                break;
            case 3:
                buffer = gStringVar2;
                break;
            case 4:
                buffer = gStringVar3;
                break;
            default:
                return 0;
            }
            // fallthrough
        case TEXT_DYNAMIC:
            if (buffer == NULL)
                buffer = Sub_0804AFE4(*++str);
            while (*buffer != TEXT_STRING_END)
            {
                lineWidth += func(*buffer) + spacing;
                buffer++;
            }
            buffer = NULL;
            break;
        case TEXT_CONTROL:
            switch (*++str)
            {
            case TEXT_CTRL_ALL_COLORS:
                ++str;
                // fallthrough
            case TEXT_CTRL_PLAY_MUSIC:
            case TEXT_CTRL_PLAY_SOUND:
                ++str;
                // fallthrough
            case TEXT_CTRL_FG_COLOR:
            case TEXT_CTRL_BG_COLOR:
            case TEXT_CTRL_SHADOW_COLOR:
            case TEXT_CTRL_PALETTE:
            case TEXT_CTRL_PAUSE:
            case TEXT_CTRL_ESCAPE:
            case TEXT_CTRL_SET_X:
            case TEXT_CTRL_SET_Y:
                ++str;
                break;
            case TEXT_CTRL_FONT:
                func = Sub_0801AA20(*++str);
                if (func == NULL)
                    return 0;
                if (letterSpacing == -1)
                    spacing = Sub_08015A18(*str, 2);
                break;
            case TEXT_CTRL_CLEAR:
            case TEXT_CTRL_SKIP:
            case TEXT_CTRL_CLEAR_TO:
            case TEXT_CTRL_MIN_SPACING:
                ++str;
                break;
            case TEXT_CTRL_RESET_FONT:
            case TEXT_CTRL_WAIT_KEY:
            case TEXT_CTRL_WAIT_SOUND:
            case TEXT_CTRL_FILL_WINDOW:
            case TEXT_CTRL_FONT_SET_A:
            case TEXT_CTRL_FONT_SET_B:
            default:
                break;
            }
            break;
        case TEXT_ICON:
        case TEXT_EXTRA_SYMBOL:
            lineWidth += func(*++str | 0x100) + spacing;
            break;
        case TEXT_PROMPT_SCROLL:
        case TEXT_PROMPT_CLEAR:
            break;
        default:
            lineWidth += func(*str) + spacing;
            break;
        }
        ++str;
    }

    if (lineWidth > width)
        return lineWidth;
    return width;
}

// 0x0801AC20 (walk a string applying its color codes, then restore the colors)
bool32 Sub_0801AC20(u32 unused0, u32 unused1, const u8 *str)
{
    u8 shadowColor;
    u8 fgColor;
    u8 bgColor;
    const u8 *strLocal;
    s32 pos;
    s32 ch;
    s32 ctrl;
    u8 savedColors[3];

    Text_SaveColors(&savedColors[0], &savedColors[1], &savedColors[2]);

    fgColor = 1;
    bgColor = 0;
    shadowColor = 3;
    Text_SetColors(1, 0, 3);

    strLocal = str;
    pos = 0;

    do
    {
        ch = strLocal[pos++];
        switch (ch)
        {
        case TEXT_CONTROL:
            ctrl = strLocal[pos++];
            switch (ctrl)
            {
            case TEXT_CTRL_ALL_COLORS:
                fgColor = strLocal[pos++];
                bgColor = strLocal[pos++];
                shadowColor = strLocal[pos++];
                Text_SetColors(fgColor, bgColor, shadowColor);
                break;
            case TEXT_CTRL_FG_COLOR:
                fgColor = strLocal[pos++];
                Text_SetColors(fgColor, bgColor, shadowColor);
                break;
            case TEXT_CTRL_BG_COLOR:
                bgColor = strLocal[pos++];
                Text_SetColors(fgColor, bgColor, shadowColor);
                break;
            case TEXT_CTRL_SHADOW_COLOR:
                shadowColor = strLocal[pos++];
                Text_SetColors(fgColor, bgColor, shadowColor);
                break;
            case TEXT_CTRL_PLAY_MUSIC:
            case TEXT_CTRL_PLAY_SOUND:
                pos++;
                // fallthrough
            case TEXT_CTRL_PALETTE:
            case TEXT_CTRL_FONT:
            case TEXT_CTRL_PAUSE:
            case TEXT_CTRL_ESCAPE:
            case TEXT_CTRL_SET_X:
            case TEXT_CTRL_SET_Y:
            case TEXT_CTRL_CLEAR:
            case TEXT_CTRL_SKIP:
            case TEXT_CTRL_CLEAR_TO:
            case TEXT_CTRL_MIN_SPACING:
                pos++;
                break;
            case TEXT_CTRL_RESET_FONT:
            case TEXT_CTRL_WAIT_KEY:
            case TEXT_CTRL_WAIT_SOUND:
            case TEXT_CTRL_FILL_WINDOW:
            case TEXT_CTRL_FONT_SET_A:
            case TEXT_CTRL_FONT_SET_B:
            default:
                break;
            }
            break;
        case TEXT_DYNAMIC:
        case TEXT_ICON:
        case TEXT_EXTRA_SYMBOL:
        case TEXT_PLACEHOLDER:
            pos++;
            break;
        case TEXT_PROMPT_SCROLL:
        case TEXT_PROMPT_CLEAR:
        case TEXT_NEWLINE:
        case TEXT_STRING_END:
            break;
        default:
            break;
        }
    } while (ch != TEXT_STRING_END);

    Text_RestoreColors(&savedColors[0], &savedColors[1], &savedColors[2]);
    return TRUE;
}

// 0x0801AD70 (draw a button icon, returns its width)
u8 Sub_0801AD70(u8 windowId, u8 icon, u16 x, u16 y)
{
    Window_BlitRect(windowId, gTextIconTiles[gTextIcons[icon].tile], 0, 0, 128, 128, x, y,
        gTextIcons[icon].width, gTextIcons[icon].height);
    return gTextIcons[icon].width;
}

// 0x0801ADC0
u8 Sub_0801ADC0(u8 icon)
{
    return gTextIcons[icon].tile;
}

// 0x0801ADD0
u8 Sub_0801ADD0(u8 icon)
{
    return gTextIcons[icon].width;
}

// 0x0801ADE0
u8 Sub_0801ADE0(u8 icon)
{
    return gTextIcons[icon].height;
}

// 0x0801ADF0 (allocate the enemy pool)
void Sub_0801ADF0(void)
{
    if (gEnemies == NULL)
    {
        gEnemyCount = 0;
        gEnemySpritePriority = 1;
        gEnemies = AllocZeroed(ENEMY_COUNT * sizeof(struct Enemy));
    }
}

// 0x0801AE20 (free the enemy pool)
void Sub_0801AE20(void)
{
    if (gEnemies != NULL)
    {
        Free(gEnemies);
        gEnemies = NULL;
    }
}

// 0x0801AE3C (find a free slot)
struct Enemy *Sub_0801AE3C(void)
{
    struct Enemy *enemy = gEnemies;
    s32 count = ENEMY_COUNT;
    s32 i;

    for (i = 0; i < count; i++, enemy++)
    {
        if (enemy->gs == NULL)
        {
            gEnemyCount++;
            return enemy;
        }
    }
    return NULL;
}

// 0x0801AE70 (release a slot)
void Sub_0801AE70(struct Enemy *enemy)
{
    CpuFill32(0, enemy, sizeof(*enemy));
    gEnemyCount--;
}

// 0x0801AE98
struct Enemy *Sub_0801AE98(void)
{
    return gEnemies;
}

// 0x0801AEA4
s32 Sub_0801AEA4(void)
{
    return ENEMY_COUNT;
}

// 0x0801AEA8
void Sub_0801AEA8(u16 roomId)
{
    Sub_08012784(roomId);
}

// 0x0801AEB8 (put an enemy of the given height on its block's floor)
void Sub_0801AEB8(struct Enemy *enemy, s32 height)
{
    enemy->spawnPos.y += ~(height - 8);
    enemy->pos = enemy->spawnPos;
    Sub_0801CECC(enemy);
}

// 0x0801AED0
void Sub_0801AED0(struct Enemy *enemy, s32 height)
{
    if (Sub_08012A00(enemy->typeId) == TRUE)
        Sub_0801AEB8(enemy, height);
}

// 0x0801AEF0 (update a sprite's position and visibility)
void Sub_0801AEF0(struct Enemy *enemy, struct SpriteObj *sprite)
{
    sprite->x = enemy->pos.x;
    sprite->y = enemy->pos.y;
    if ((u8)Sub_0800DE38(enemy->gs, &enemy->body) == TRUE)
        sprite->hidden = FALSE;
    else
        sprite->hidden = TRUE;
}

// 0x0801AF20 (create an enemy's sprite)
struct SpriteObj *Sub_0801AF20(struct Enemy *enemy, u8 shapeSize)
{
    struct SpriteTemplate template = {2, 1, 5};
    struct SpriteObj *sprite;

    template.paletteNum = Sub_0801C0E4(enemy);
    template.shapeSize = shapeSize;
    template.priority = gEnemySpritePriority;
    sprite = Sprite_CreateRetry(&template, enemy->pos.x, enemy->pos.y, 150);
    if (sprite == NULL)
        return NULL;
    sprite->useCamera = TRUE;
    Sub_0801B07C(sprite, enemy->class);
    return sprite;
}

// 0x0801AF9C (the same with a tile count depending on the shape)
struct SpriteObj *Sub_0801AF9C(struct Enemy *enemy, u8 shapeSize)
{
    struct SpriteTemplate template = {2, 1, 5};
    struct SpriteObj *sprite;
    u16 tileCount;

    template.paletteNum = Sub_0801C0E4(enemy);
    template.shapeSize = shapeSize;
    template.priority = gEnemySpritePriority;
    sprite = Sprite_CreateRetry(&template, enemy->pos.x, enemy->pos.y, 150);
    if (sprite == NULL)
        return NULL;
    sprite->useCamera = TRUE;

    switch (shapeSize)
    {
    case 3:
        tileCount = 64;
        break;
    case 7:
    case 11:
        tileCount = 32;
        break;
    default:
        tileCount = 16;
        break;
    }
    Sprite_AllocTiles((struct Sprite *)sprite, enemy->class->tiles, tileCount, 412, 612);
    return sprite;
}

// 0x0801B04C
void Sub_0801B04C(struct SpriteObj *sprite)
{
    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    Sprite_Clear((struct Sprite *)sprite);
}

// 0x0801B064
void Sub_0801B064(struct SpriteObj *sprite)
{
    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    Sprite_Clear((struct Sprite *)sprite);
}

// 0x0801B07C
u16 Sub_0801B07C(struct SpriteObj *sprite, const struct EnemyClass *class)
{
    return Sprite_AllocTiles((struct Sprite *)sprite, class->tiles, 16, 412, 612);
}

// 0x0801B09C (shake a sprite by one pixel)
void Sub_0801B09C(struct SpriteObj *sprite, u32 shake)
{
    if (shake == TRUE)
        sprite->offsetX = sprite->anim.timer & 1;
    else
        sprite->offsetX = 0;
}

// 0x0801B0B4
void Sub_0801B0B4(u8 index)
{
    if (index != ENEMY_INDEX_NONE)
        Sub_08011F50(index);
}

// 0x0801B0C8
void Sub_0801B0C8(struct GameState *gs, const struct EnemySpawn *spawn)
{
    Sub_0801B188(gs, spawn, NULL);
}

// 0x0801B0D4 (create an enemy)
struct Enemy *Sub_0801B0D4(struct GameState *gs, const struct EnemySpawn *spawn, struct Enemy *parent, const struct EnemyClass *class, const struct EnemyType *type)
{
    struct Enemy *enemy = Sub_0801AE3C();

    enemy->gs = gs;
    enemy->typeId = spawn->type;
    enemy->param = spawn->param;
    enemy->index = spawn->index;
    enemy->state = 1;
    enemy->flags = class->flags;
    enemy->class = class;
    enemy->type = type;
    enemy->parent = parent;

    if (enemy->index != ENEMY_INDEX_NONE)
        enemy->hitPoints = Sub_08012588(enemy->index);
    else
        enemy->hitPoints = Sub_0801C114(enemy);
    enemy->maxHitPoints = Sub_0801C114(enemy);
    enemy->lastHitId = 0;

    enemy->spawnPos.x = spawn->x;
    enemy->spawnPos.y = spawn->y;
    enemy->prevPos = enemy->pos = enemy->spawnPos;
    enemy->fixedPos.x.part.pixel = spawn->x;
    enemy->fixedPos.y.part.pixel = spawn->y;
    enemy->fixedPos.x.part.frac = 0;
    enemy->fixedPos.y.part.frac = 0;
    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;

    enemy->task = Task_Create((TaskFunc)Sub_0801B1F4, enemy, class->priority);
    class->init(enemy, spawn);
    return enemy;
}

// 0x0801B188 (create an enemy from its type id)
struct Enemy *Sub_0801B188(struct GameState *gs, const struct EnemySpawn *spawn, struct Enemy *parent)
{
    const struct EnemyClass *class = gEnemyClasses[spawn->type];

    return Sub_0801B0D4(gs, spawn, parent, class, Sub_08012A58(spawn->type));
}

// 0x0801B1C4 (destroy an enemy)
void Sub_0801B1C4(struct Enemy *enemy)
{
    struct Task *task = enemy->task;

    Sub_08012568(enemy->index, enemy->hitPoints);
    enemy->class->destroy(enemy);
    Sub_0801AE70(enemy);
    Task_Destroy(task);
}

// 0x0801B1F4 (enemy task)
void Sub_0801B1F4(struct Task *task, struct Enemy *enemy)
{
    gCurrentEnemy = enemy;

    if (Sub_0800B234(enemy->gs, 8) == TRUE)
        return;
    if (enemy->state & ENEMY_STATE_DISABLED)
        return;

    if ((enemy->flags & ENEMY_CLASS_DESPAWNS) && Sub_0801B5E0(enemy) == 0)
    {
        Sub_08011F10(enemy->index);
        Sub_0801B1C4(enemy);
        gCurrentEnemy = NULL;
        return;
    }

    if (Player_GetDrillGear(enemy->gs) == DRILL_GEAR_NONE)
    {
        if (enemy->drillHitting)
        {
            enemy->drillReleased = TRUE;
            enemy->drillHitting = FALSE;
            enemy->lastHitId = 0;
        }
        enemy->drillTouching = FALSE;
    }

    enemy->class->update(enemy);
    enemy->drillReleased = FALSE;
    gCurrentEnemy = NULL;
}

// 0x0801B298
struct Enemy *Sub_0801B298(struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y)
{
    struct EnemySpawn spawn;

    spawn.type = typeId;
    spawn.param = param;
    spawn.index = ENEMY_INDEX_NONE;
    spawn.x = x;
    spawn.y = y;
    return Sub_0801B188(gs, &spawn, NULL);
}

// 0x0801B2C4
struct Enemy *Sub_0801B2C4(struct Enemy *parent, u32 typeId, u32 param, s16 x, s16 y)
{
    struct EnemySpawn spawn;

    spawn.type = typeId;
    spawn.param = param;
    spawn.index = ENEMY_INDEX_NONE;
    spawn.x = x;
    spawn.y = y;
    return Sub_0801B188(parent->gs, &spawn, parent);
}

// 0x0801B2F4 (replace types 2 to 4 once the game was cleared)
bool32 Sub_0801B2F4(struct Enemy *enemy)
{
    struct EnemySpawn spawn;
    u32 param;

    if (!GameState_HasClearKey(enemy->gs))
        return FALSE;

    switch (enemy->typeId)
    {
    case 2:
        param = 19;
        break;
    case 3:
        param = 29;
        break;
    case 4:
        param = 39;
        break;
    default:
        return FALSE;
    }

    spawn.type = 175;
    spawn.param = param;
    spawn.index = enemy->index;
    spawn.x = enemy->spawnPos.x;
    spawn.y = enemy->spawnPos.y;
    Sub_0801B188(enemy->gs, &spawn, NULL);
    Sub_0801B1C4(enemy);
    return TRUE;
}

// 0x0801B358
struct Enemy *Sub_0801B358(const struct EnemyClass *class, struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y, u32 paletteId)
{
    struct EnemySpawn spawn;

    spawn.type = typeId;
    spawn.param = param;
    spawn.index = ENEMY_INDEX_NONE;
    spawn.x = x;
    spawn.y = y;
    if (paletteId != 0)
        Sub_08012810(paletteId);
    return Sub_0801B0D4(gs, &spawn, NULL, class, NULL);
}

// 0x0801B3A8
struct SpriteObj *Sub_0801B3A8(struct Enemy *enemy, u8 shapeSize, u32 paletteId)
{
    struct SpriteObj *sprite = Sub_0801AF20(enemy, shapeSize);

    sprite->oam.bits.paletteNum = Sub_08012810(paletteId);
    return sprite;
}

// 0x0801B3D4
struct SpriteObj *Sub_0801B3D4(struct Enemy *enemy, u8 shapeSize, u32 paletteId)
{
    struct SpriteObj *sprite = Sub_0801AF9C(enemy, shapeSize);

    sprite->oam.bits.paletteNum = Sub_08012810(paletteId);
    return sprite;
}

// 0x0801B400
struct Enemy *Sub_0801B400(const struct EnemyClass *class, struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y, const struct EnemyType *type)
{
    struct EnemySpawn spawn;

    spawn.type = typeId;
    spawn.param = param;
    spawn.index = ENEMY_INDEX_NONE;
    spawn.x = x;
    spawn.y = y;
    return Sub_0801B0D4(gs, &spawn, NULL, class, type);
}

// 0x0801B440 (does the enemy touch a rectangle)
bool32 Sub_0801B440(struct Enemy *enemy, const struct MapRect *rect)
{
    if (Sub_08012D78(&enemy->hitRect, rect) == TRUE)
    {
        enemy->hitByDrill = FALSE;
        return TRUE;
    }
    return FALSE;
}

// 0x0801B464 (does the enemy touch the drill or a rectangle)
bool32 Sub_0801B464(struct Enemy *enemy, const struct MapRect *rect)
{
    struct MapRect drillRect;

    if (Sub_08017604(enemy->gs, &drillRect) != DRILL_SIDE_NONE && Sub_08012D78(&enemy->hitRect, &drillRect) == TRUE)
    {
        enemy->hitByDrill = TRUE;
        return TRUE;
    }
    if (Sub_08012D78(&enemy->hitRect, rect) == TRUE)
    {
        enemy->hitByDrill = FALSE;
        return TRUE;
    }
    return FALSE;
}

// 0x0801B4B4 (apply a drill hit: 0 already hit, 1 damaged, 2 killed)
u32 Sub_0801B4B4(struct Enemy *enemy, const struct DrillHit *hit, u16 flags)
{
    s16 x, y;
    u32 oldHitPoints;
    u8 damage = hit->damage;
    u8 id = hit->id;

    Sub_080117FC(enemy->gs, PLAYER_EVENT_DRILL_HIT);
    if (id == enemy->lastHitId)
        return 0;

    enemy->lastHitId = id;
    oldHitPoints = (u16)enemy->hitPoints;
    enemy->hitPoints = oldHitPoints - damage;
    Sub_0801BEE4(enemy, hit, &x, &y);

    if (flags & ENEMY_HIT_DEBRIS)
    {
        Sub_0801BF90(enemy);
        Sub_0802AF60(enemy->gs);
    }

    if (enemy->hitPoints <= 0)
    {
        enemy->hitPoints = 0;
        enemy->state |= ENEMY_STATE_DEAD;
        if (flags & ENEMY_HIT_SHOW_GAUGE)
            Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHitPoints, enemy->hitPoints, enemy->maxHitPoints);
        if (flags & ENEMY_HIT_EFFECTS)
            Sub_0801BF10(enemy->gs, &enemy->pos);
        Sub_080117FC(enemy->gs, PLAYER_EVENT_DRILL_KILL);
        Sub_0801BE08(enemy);
        return 2;
    }

    if (flags & ENEMY_HIT_SHOW_GAUGE)
        Sub_0801D804(enemy, x, y, oldHitPoints, enemy->hitPoints, enemy->maxHitPoints);
    if (flags & ENEMY_HIT_EFFECTS)
        Sub_0802B8F0(enemy->gs);
    return 1;
}

// 0x0801B5D0
u32 Sub_0801B5D0(struct Enemy *enemy, const struct DrillHit *hit)
{
    return Sub_0801B4B4(enemy, hit, ENEMY_HIT_ALL);
}

// 0x0801B5E0 (1: on screen, 2: only its spawn point is, 0: off screen)
u32 Sub_0801B5E0(struct Enemy *enemy)
{
    struct MapRect screen;

    Sub_0800F96C(enemy->gs, &screen);
    if (Sub_08012D40(&screen, &enemy->pos) == TRUE)
        return 1;
    if (Sub_08012D40(&screen, &enemy->spawnPos) == TRUE)
        return 2;
    return 0;
}

// 0x0801B61C (apply queued damage: 0 none, 1 damaged, 2 killed)
u32 Sub_0801B61C(struct Enemy *enemy, u16 flags)
{
    if (!enemy->damaged)
        return 0;

    enemy->hitPoints -= enemy->damage;
    if (enemy->hitPoints <= 0)
    {
        enemy->hitPoints = 0;
        enemy->state |= ENEMY_STATE_DEAD;
        if (flags & 1)
            Sub_0801BF10(enemy->gs, &enemy->pos);
        return 2;
    }
    return 1;
}

// 0x0801B670
u32 Sub_0801B670(struct Enemy *enemy)
{
    return Sub_0801B61C(enemy, ENEMY_HIT_ALL);
}

// 0x0801B680 (destroy all enemies)
void Sub_0801B680(void)
{
    struct Enemy *enemy = gEnemies;
    s32 i;

    for (i = 0; i < ENEMY_COUNT; i++, enemy++)
    {
        if (enemy->gs != NULL)
            Sub_0801B1C4(enemy);
    }
}

// 0x0801B6A8
void Sub_0801B6A8(void)
{
    struct Enemy *enemy = gEnemies;
    s32 i;

    for (i = 0; i < ENEMY_COUNT; i++, enemy++)
    {
        if (enemy->gs != NULL)
            enemy->class->hide(enemy);
    }
}

// 0x0801B6D4
void Sub_0801B6D4(void)
{
    struct Enemy *enemy = gEnemies;
    s32 i;

    for (i = 0; i < ENEMY_COUNT; i++, enemy++)
    {
        if (enemy->gs != NULL)
            enemy->class->show(enemy);
    }
}

// 0x0801B700 (per-frame enemy collisions)
void Sub_0801B700(struct GameState *gs)
{
    if (Sub_0800B234(gs, 8) == TRUE)
        return;
    Sub_0801B854(gs);
    Sub_0801B72C(gs);
    Sub_0801BA3C(gs);
    Sub_0801BB58(gs);
}

// 0x0801B72C (drill against enemies)
void Sub_0801B72C(struct GameState *gs)
{
    struct MapRect rect;
    struct DrillHit hit;
    struct Enemy *enemy;
    s32 i;
    s32 hitAny = FALSE;
    s32 side = Sub_08017604(gs, &rect);
    s32 id = Sub_080176D8(gs);
    s32 damage = Sub_080176FC(gs);
    s32 direction = Sub_080175B8(gs);
    s32 gear = Player_GetDrillGear(gs);

    hit.side = side;
    hit.id = id;
    hit.damage = damage;
    hit.direction = direction;
    hit.gear = gear;

    if (side == DRILL_SIDE_NONE)
        return;

    enemy = gEnemies;
    for (i = 0; i < ENEMY_COUNT; i++, enemy++)
    {
        if (enemy->gs == NULL)
            continue;
        if (enemy->state & ENEMY_STATE_DISABLED)
            continue;
        if ((enemy->flags & ENEMY_CLASS_DRILLABLE) && !(enemy->state & ENEMY_STATE_DEAD)
            && Sub_08012D78(&rect, &enemy->drillRect) == TRUE)
        {
            enemy->drillHitting = TRUE;
            switch (enemy->class->drillHit(enemy, &hit))
            {
            case 1:
            case 2:
                hitAny = TRUE;
                break;
            }
        }
        else
        {
            enemy->drillHitting = FALSE;
            enemy->lastHitId = 0;
        }
    }
    Sub_08017790(gs, hitAny);
}

// 0x0801B854 (enemies against the player)
void Sub_0801B854(struct GameState *gs)
{
    s16 x, y;
    struct MapRect rect;
    struct EnemyHit hit;
    struct Enemy *enemy;
    s32 i;
    u32 isAlt;
    u32 mask = GameState_IsInvincible(gs) == TRUE ? ENEMY_CLASS_HURTS_B : ENEMY_CLASS_HURTS_A | ENEMY_CLASS_HURTS_B;

    Sub_0802E57C(gs, &rect);
    Sub_0801174C(gs, &x, &y);

    enemy = gEnemies;
    for (i = 0; i < ENEMY_COUNT; i++, enemy++)
    {
        if (enemy->gs == NULL)
            continue;
        if (!(enemy->flags & mask))
            continue;
        if (enemy->state & ENEMY_STATE_DISABLED)
            continue;
        if (enemy->class->touchesPlayer == NULL)
            continue;
        if (enemy->class->touchesPlayer(enemy, &rect) != TRUE)
            continue;

        hit = gDefaultEnemyHit;
        switch (enemy->class->hitPlayer(enemy, &hit))
        {
        case 0:
            break;
        case 1:
            if (GameState_IsInvincible(gs) == TRUE)
                break;
            isAlt = FALSE;
            if (hit.kind == 2)
            {
                if (!hit.silent)
                    Sub_08029E54(SOUND_PLAYER_HIT_ALT);
                isAlt = TRUE;
            }
            else
            {
                if (!hit.silent)
                    Sub_08029E54(SOUND_PLAYER_HIT);
                Sub_0806F72C(x, y, hit.kind);
            }
            if (Sub_0801DE88(-hit.damage) == TRUE)
                return;
            GameState_SetInvincible(gs, 60);
            Sub_08011A84(gs, &enemy->body);
            Sub_0800B368(gs, isAlt);
            break;
        case 3:
            GameState_SetInvincible(gs, 60);
            Sub_08011A84(gs, &enemy->body);
            return;
        case 5:
            gs->unk73 = 1;
            Sub_0801EE60(gs, &enemy->pos, enemy->typeId);
            break;
        case 6:
            gs->unk73 = 2;
            Sub_0801EE60(gs, &enemy->pos, enemy->typeId);
            break;
        case 4:
            Sub_0801EE60(gs, &enemy->pos, enemy->typeId);
            break;
        case 7:
            Sub_0800B404(gs, 1);
            Sub_0801E340(gs, &enemy->pos, enemy->typeId);
            return;
        case 8:
            Sub_0800B40C(gs, 1);
            Sub_0801E340(gs, &enemy->pos, enemy->typeId);
            return;
        case 10:
            Sub_0800B414(gs, 1);
            // fallthrough
        case 2:
        case 9:
            Sub_0801E340(gs, &enemy->pos, enemy->typeId);
            break;
        case 11:
            Sub_0800B41C(gs, 1);
            Sub_0801E340(gs, &enemy->pos, enemy->typeId);
            break;
        }
    }
}

// 0x0801BA3C (drill against enemies that only react to being touched)
void Sub_0801BA3C(struct GameState *gs)
{
    struct MapRect rect;
    struct DrillHit hit;
    struct Enemy *enemy;
    s32 i;
    s32 hitAny = FALSE;
    s32 side = Sub_08017604(gs, &rect);
    s32 id = Sub_080176D8(gs);
    s32 damage = Sub_080176FC(gs);
    s32 direction = Sub_080175B8(gs);
    s32 gear = Player_GetDrillGear(gs);

    hit.side = side;
    hit.id = id;
    hit.damage = damage;
    hit.direction = direction;
    hit.gear = gear;

    if (side == DRILL_SIDE_NONE)
        return;

    enemy = gEnemies;
    for (i = 0; i < ENEMY_COUNT; i++, enemy++)
    {
        if (enemy->gs == NULL)
            continue;
        if (enemy->state & ENEMY_STATE_DISABLED)
            continue;
        if ((enemy->flags & ENEMY_CLASS_DRILL_TOUCH) && !(enemy->state & ENEMY_STATE_DEAD)
            && Sub_08012D78(&rect, &enemy->drillRect) == TRUE)
        {
            enemy->drillTouching = TRUE;
            enemy->class->drillTouch(enemy, &hit);
            hitAny = TRUE;
        }
        else
        {
            enemy->drillTouching = FALSE;
        }
    }
    Sub_08017790(gs, hitAny);
}

// 0x0801BB58 (run the callbacks of enemies with queued damage)
void Sub_0801BB58(struct GameState *gs)
{
    struct Enemy *enemy = gEnemies;
    s32 i;

    for (i = 0; i < ENEMY_COUNT; i++, enemy++)
    {
        if (enemy->gs != NULL && (enemy->flags & ENEMY_CLASS_DAMAGEABLE) && enemy->damaged
            && !(enemy->state & ENEMY_STATE_DISABLED))
        {
            enemy->class->damaged(enemy);
            enemy->damaged = FALSE;
            enemy->damage = 0;
            enemy->damageSource = 0xFF;
        }
    }
}

// 0x0801BBB0 (queue damage)
void Sub_0801BBB0(struct Enemy *enemy, u32 damaged, u32 damage, u32 source)
{
    if (enemy->gs != NULL && (enemy->flags & ENEMY_CLASS_DAMAGEABLE))
    {
        enemy->damaged = damaged;
        enemy->damage += damage;
        enemy->damageSource = source;
    }
}

// 0x0801BBE4
bool32 Sub_0801BBE4(struct Enemy *enemy)
{
    if (enemy->drillReleased && enemy->hitPoints > 0)
        return TRUE;
    return FALSE;
}

// 0x0801BC0C (iterate over the enemies of one type)
struct Enemy *Sub_0801BC0C(s32 *pos, u16 typeId)
{
    struct Enemy *enemy = &gEnemies[*pos];

    while (*pos < ENEMY_COUNT)
    {
        (*pos)++;
        if (enemy->gs != NULL && enemy->typeId == typeId)
            return enemy;
        enemy++;
    }
    return NULL;
}

// 0x0801BC50 (iterate over the enemies accepted by a callback)
struct Enemy *Sub_0801BC50(s32 *pos, bool32 (*func)(struct Enemy *enemy, void *arg), void *arg)
{
    struct Enemy *enemy = &gEnemies[*pos];

    while (*pos < ENEMY_COUNT)
    {
        (*pos)++;
        if (enemy->gs != NULL && func(enemy, arg) == TRUE)
            return enemy;
        enemy++;
    }
    return NULL;
}

// 0x0801BC98 (iterate over the enemies in a rectangle)
struct Enemy *Sub_0801BC98(s32 *pos, const struct MapRect *rect)
{
    struct Enemy *enemy = &gEnemies[*pos];

    while (*pos < ENEMY_COUNT)
    {
        (*pos)++;
        if (enemy->gs != NULL && Sub_08012D78(&enemy->body, rect) == TRUE)
            return enemy;
        enemy++;
    }
    return NULL;
}

// 0x0801BCE0 (iterate over the enemies of one type in a rectangle)
struct Enemy *Sub_0801BCE0(s32 *pos, u16 typeId, const struct MapRect *rect)
{
    struct Enemy *enemy = &gEnemies[*pos];

    while (*pos < ENEMY_COUNT)
    {
        (*pos)++;
        if (enemy->gs != NULL && enemy->typeId == typeId && Sub_08012D78(&enemy->body, rect) == TRUE)
            return enemy;
        enemy++;
    }
    return NULL;
}

// 0x0801BD34
struct Enemy *Sub_0801BD34(s32 *pos, const struct MapRect *rect)
{
    struct Enemy *enemy = &gEnemies[*pos];

    while (*pos < ENEMY_COUNT)
    {
        (*pos)++;
        if (enemy->gs != NULL && Sub_0801293C(enemy->typeId) == TRUE && Sub_08012D78(&enemy->body, rect) == TRUE)
            return enemy;
        enemy++;
    }
    return NULL;
}

// 0x0801BD88 (iterate over the children of an enemy)
struct Enemy *Sub_0801BD88(s32 *pos, struct Enemy *parent)
{
    struct Enemy *enemy = &gEnemies[*pos];

    while (*pos < ENEMY_COUNT)
    {
        (*pos)++;
        if (enemy->gs != NULL && enemy->parent == parent)
            return enemy;
        enemy++;
    }
    return NULL;
}

// 0x0801BDC8 (create the enemy of a placed room object)
struct Enemy *Sub_0801BDC8(struct GameState *gs, u32 index)
{
    struct EnemySpawn spawn;

    if (index != ENEMY_INDEX_NONE && !Sub_08011EB0(index))
    {
        Sub_08011E90(index);
        Sub_08012710(gs, index, &spawn);
        return Sub_0801B188(gs, &spawn, NULL);
    }
    return NULL;
}

// 0x0801BE08 (remember the drill's state)
void Sub_0801BE08(struct Enemy *enemy)
{
    enemy->drillGear = Player_GetDrillGear(enemy->gs);
    enemy->drillSide = Sub_080175A8(enemy->gs);
}

// 0x0801BE28 (explode)
void Sub_0801BE28(struct Enemy *enemy)
{
    if (enemy->typeId == 224 || enemy->typeId == 225)
        Sub_08029E54(SOUND_ENEMY_DEATH_ALT);
    else
        Sub_08029E54(SOUND_ENEMY_DEATH);
    Sub_0802B184(enemy->gs, enemy->pos, enemy->drillGear, enemy->drillSide);
}

// 0x0801BE68
void Sub_0801BE68(struct Enemy *enemy, s16 x, s16 y, s32 part)
{
    struct MapOffset pos;
    s16 gear = enemy->drillGear;
    u8 side = enemy->drillSide;

    Sub_08012BAC(&pos, x, y);
    if (part > 0)
    {
        pos.x -= 16;
        pos.y -= 16;
    }
    part++;
    Sub_0802A304(enemy->gs, &pos, side, gear, part);
}

// 0x0801BECC
void Sub_0801BECC(struct Enemy *enemy, s32 part)
{
    Sub_0801BE68(enemy, enemy->pos.x, enemy->pos.y, part);
}

// 0x0801BEE4
void Sub_0801BEE4(struct Enemy *enemy, const struct DrillHit *hit, s16 *x, s16 *y)
{
    *x = gDrillHitOffsets[hit->direction].x;
    *y = gDrillHitOffsets[hit->direction].y;
}

// 0x0801BF10 (drop an item, one time in four)
bool32 Sub_0801BF10(struct GameState *gs, const struct MapOffset *pos)
{
    if ((Random() & 15) <= 3)
    {
        Sub_0801B298(gs, 174, 0, pos->x, pos->y);
        return TRUE;
    }
    return FALSE;
}

// 0x0801BF48
void Sub_0801BF48(struct SpriteAnimState *state, struct SpriteObj *sprite)
{
    SpriteAnim_SaveState(sprite, state);
}

// 0x0801BF58
void Sub_0801BF58(struct SpriteAnimState *state, struct SpriteObj *sprite)
{
    SpriteAnim_RestoreState(sprite, state);
}

// 0x0801BF68
void Sub_0801BF68(struct SpriteAffineState *state, u32 matrixNum)
{
    SpriteAffine_SaveState(matrixNum, state);
}

// 0x0801BF7C
void Sub_0801BF7C(struct SpriteAffineState *state, u32 matrixNum)
{
    SpriteAffine_RestoreState(matrixNum, state);
}

// 0x0801BF90 (debris at the tip of the drill)
void Sub_0801BF90(struct Enemy *enemy)
{
    struct MapOffset pos;
    s32 gear;
    u32 debris;

    Sub_0802E7C4(enemy->gs, &pos);
    gear = Player_GetDrillGear(enemy->gs);
    debris = Sub_0801C0B4(enemy);
    Sub_0802B5C8(enemy->gs, &pos, gear, debris);
}

// 0x0801BFC0
u32 Sub_0801BFC0(struct Enemy *enemy, u32 arg1, u32 useDebris)
{
    u32 debris;

    if (!useDebris)
        debris = 2;
    else
        debris = Sub_0801C0B4(enemy);
    return Sub_0802B668(enemy->gs, debris, arg1);
}

// 0x0801BFE4
bool32 Sub_0801BFE4(struct Enemy *enemy, u32 arg1, u32 useDebris)
{
    if (Sub_0801BFC0(enemy, arg1, useDebris) == TRUE)
    {
        Sub_0802AF60(enemy->gs);
        if (!useDebris)
            Sub_08029E54(75);
        return TRUE;
    }
    return FALSE;
}

// 0x0801C010
bool32 Sub_0801C010(struct Enemy *enemy, u32 arg1)
{
    if (enemy->drillHitting || enemy->drillTouching)
        return FALSE;
    Sub_0802B660(arg1);
    return TRUE;
}

// 0x0801C030
bool8 Sub_0801C030(struct Enemy *enemy, u8 halfWidth, u8 halfHeight)
{
    struct MapRect rect;

    rect.top = enemy->pos.y - halfHeight;
    rect.bottom = enemy->pos.y + halfHeight;
    rect.left = enemy->pos.x - halfWidth;
    rect.right = enemy->pos.x + halfWidth;
    return Sub_0800DDD4(enemy->gs, &rect);
}

// 0x0801C084
u32 Sub_0801C084(struct Enemy *enemy, s32 index)
{
    if (enemy->type == NULL)
        return 0;
    return enemy->type->damage[index];
}

// 0x0801C09C
u32 Sub_0801C09C(struct Enemy *enemy, s32 index)
{
    if (enemy->type == NULL)
        return 3;
    return enemy->type->hitKind[index];
}

// 0x0801C0B4
u32 Sub_0801C0B4(struct Enemy *enemy)
{
    if (enemy->type == NULL)
        return 0;
    return enemy->type->debris;
}

// 0x0801C0C8
bool32 Sub_0801C0C8(struct Enemy *enemy)
{
    if (enemy->type == NULL || !enemy->type->unkA_0)
        return FALSE;
    return TRUE;
}

// 0x0801C0E4
u32 Sub_0801C0E4(struct Enemy *enemy)
{
    if (enemy->type == NULL)
        return 0xFF;
    return Sub_08012810(enemy->type->paletteId);
}

// 0x0801C0FC
u32 Sub_0801C0FC(struct Enemy *enemy)
{
    if (enemy->type == NULL)
        return 0xFF;
    return Sub_080128C8(enemy->type->paletteId);
}

// 0x0801C114
s32 Sub_0801C114(struct Enemy *enemy)
{
    if (enemy->type == NULL)
        return 0;
    return enemy->type->hitPoints;
}

// 0x0801C128
void Sub_0801C128(struct Enemy *enemy, struct EnemyHit *hit, s32 index)
{
    hit->damage = Sub_0801C084(enemy, index);
    hit->kind = Sub_0801C09C(enemy, index);
}

// 0x0801C158
void Sub_0801C158(void)
{
    Sub_080AD5EC();
}

// 0x0801C164
void Sub_0801C164(u32 priority)
{
    gEnemySpritePriority = priority;
}

// 0x0801C170
u8 Sub_0801C170(void)
{
    return gEnemySpritePriority;
}

// 0x0801C17C (turn around)
void Sub_0801C17C(struct Enemy *enemy)
{
    enemy->direction = Sub_08012CF8(enemy->direction);
}

// 0x0801C194 (face the player)
void Sub_0801C194(struct Enemy *enemy)
{
    struct MapOffset playerPos;

    Sub_080117BC(enemy->gs, &playerPos);
    if (playerPos.x < enemy->pos.x)
        enemy->direction = 2;
    else
        enemy->direction = 3;
}

// 0x0801C1C8 (move by the current speed)
void Sub_0801C1C8(struct Enemy *enemy)
{
    s16 dx, dy;

    enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
    enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
    dx = enemy->fixedPos.x.part.pixel - enemy->pos.x;
    dy = enemy->fixedPos.y.part.pixel - enemy->pos.y;
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    Sub_08012BE4(&enemy->body, dx, dy);
    Sub_08012BE4(&enemy->hitRect, dx, dy);
    Sub_08012BE4(&enemy->drillRect, dx, dy);
}

// 0x0801C228 (move horizontally, following slopes)
void Sub_0801C228(struct Enemy *enemy, s32 speedX)
{
    enemy->speed.x.fixed = speedX;
    enemy->speed.y.part.pixel = Sub_08015010(enemy->gs, (enemy->fixedPos.x.fixed + speedX) >> 16, enemy->body.bottom);
    enemy->speed.y.part.frac = 0;
    Sub_0801C1C8(enemy);
}

// 0x0801C258 (move by whole pixels)
void Sub_0801C258(struct Enemy *enemy, s16 dx, s16 dy)
{
    s16 *x = &enemy->fixedPos.x.part.pixel;
    // FAKEMATCH: the second address has to be recomputed instead of derived from the first
    register s16 *y asm("r2");

    *x += dx;
    y = &enemy->fixedPos.y.part.pixel;
    *y += dy;
    enemy->pos.x += dx;
    enemy->pos.y += dy;
    Sub_08012BE4(&enemy->body, dx, dy);
    Sub_08012BE4(&enemy->hitRect, dx, dy);
    Sub_08012BE4(&enemy->drillRect, dx, dy);
}

// 0x0801C2B4 (distance the current speed moves by, in pixels)
void Sub_0801C2B4(struct Enemy *enemy, s16 *dx, s16 *dy)
{
    struct EnemyVec pos = enemy->fixedPos;

    pos.x.fixed += enemy->speed.x.fixed;
    pos.y.fixed += enemy->speed.y.fixed;
    *dx = pos.x.part.pixel - enemy->pos.x;
    *dy = pos.y.part.pixel - enemy->pos.y;
}

// 0x0801C2D8 (move, stopping at blocks; TRUE if something was hit)
bool32 Sub_0801C2D8(struct Enemy *enemy)
{
    s16 dx, dy;

    Sub_0801C2B4(enemy, &dx, &dy);
    if (Sub_080149A8(enemy->gs, &enemy->body, &dx, &dy))
    {
        Sub_0801C258(enemy, dx, dy);
        return TRUE;
    }
    Sub_0801C1C8(enemy);
    return FALSE;
}

// 0x0801C320 (bottom center of a rectangle)
void Sub_0801C320(const struct MapRect *rect, s16 *x, s16 *y)
{
    *x = (rect->left + rect->right) / 2;
    *y = rect->bottom;
}

// 0x0801C340 (would there be ground after moving, by distance)
bool32 Sub_0801C340(struct Enemy *enemy)
{
    s16 dx, dy;
    s16 x, y;

    Sub_0801C2B4(enemy, &dx, &dy);
    Sub_0801C320(&enemy->body, &x, &y);
    if (Sub_0800CFA0(enemy->gs, x + dx, y + dy + 4))
        return TRUE;
    if (dx < 0 && Sub_08014DC0(enemy->gs, enemy->body.left + dx, enemy->body.bottom + dy + 1))
        return TRUE;
    if (dx > 0 && Sub_08014DC0(enemy->gs, enemy->body.right + dx, enemy->body.bottom + dy + 1))
        return TRUE;
    return FALSE;
}

// 0x0801C3F0 (would there be ground after moving, by speed)
bool32 Sub_0801C3F0(struct Enemy *enemy)
{
    s16 dx, dy;
    s16 x, y;

    Sub_0801C2B4(enemy, &dx, &dy);
    Sub_0801C320(&enemy->body, &x, &y);
    if (Sub_0800CFA0(enemy->gs, x + dx, y + dy + 4))
        return TRUE;
    if (enemy->speed.x.fixed < 0 && Sub_08014DC0(enemy->gs, enemy->body.left + dx, enemy->body.bottom + dy + 1))
        return TRUE;
    if (enemy->speed.x.fixed > 0 && Sub_08014DC0(enemy->gs, enemy->body.right + dx, enemy->body.bottom + dy + 1))
        return TRUE;
    return FALSE;
}

// 0x0801C49C (standing on the ground, with any part of the body)
bool32 Sub_0801C49C(struct Enemy *enemy)
{
    s16 x, y;

    Sub_0801C320(&enemy->body, &x, &y);
    if (Sub_08014DC0(enemy->gs, x, y + 1)
     || Sub_08014DC0(enemy->gs, enemy->body.left, enemy->body.bottom + 1)
     || Sub_08014DC0(enemy->gs, enemy->body.right, enemy->body.bottom + 1))
        return TRUE;
    return FALSE;
}

// 0x0801C50C (standing on the ground, with the center of the body)
bool32 Sub_0801C50C(struct Enemy *enemy)
{
    s16 x, y;

    Sub_0801C320(&enemy->body, &x, &y);
    if (Sub_08014DC0(enemy->gs, x, y + 1))
        return TRUE;
    return FALSE;
}

// 0x0801C548
bool32 Sub_0801C548(struct Enemy *enemy)
{
    if (Sub_0801C49C(enemy) == TRUE || Sub_0801C50C(enemy) == TRUE)
        return TRUE;
    return FALSE;
}

// 0x0801C56C (move, stopping at blocks and at the edges of an optional area)
bool32 Sub_0801C56C(struct Enemy *enemy, const struct MapRect *area)
{
    s16 dx, dy;
    bool32 hit = FALSE;

    Sub_0801C2B4(enemy, &dx, &dy);
    if (Sub_080149A8(enemy->gs, &enemy->body, &dx, &dy))
        hit = TRUE;
    if (area != NULL && Sub_080130AC(&enemy->body, area, &dx, &dy) == TRUE)
        hit = TRUE;
    if (hit == TRUE)
        Sub_0801C258(enemy, dx, dy);
    else
        Sub_0801C1C8(enemy);
    return hit;
}

// 0x0801C5DC (distance Sub_0801C56C would move by)
void Sub_0801C5DC(struct Enemy *enemy, const struct MapRect *area, struct EnemyVec *out)
{
    s16 dx, dy;
    bool32 hit = FALSE;

    Sub_0801C2B4(enemy, &dx, &dy);
    if (Sub_080149A8(enemy->gs, &enemy->body, &dx, &dy))
        hit = TRUE;
    if (area != NULL && Sub_080130AC(&enemy->body, area, &dx, &dy) == TRUE)
        hit = TRUE;
    out->x.part.pixel = dx;
    out->y.part.pixel = dy;
}

// 0x0801C624 (would moving hit a block)
bool32 Sub_0801C624(struct Enemy *enemy)
{
    s16 dx, dy;
    bool32 hit = FALSE;

    Sub_0801C2B4(enemy, &dx, &dy);
    if (Sub_080149A8(enemy->gs, &enemy->body, &dx, &dy))
        hit = TRUE;
    return hit;
}

// 0x0801C654
bool32 Sub_0801C654(struct Enemy *enemy)
{
    s16 dx, dy;
    bool32 hit = FALSE;

    Sub_0801C2B4(enemy, &dx, &dy);
    if (Sub_080149A8(enemy->gs, &enemy->body, &dx, &dy) == 1)
        hit = TRUE;
    return hit;
}

// 0x0801C688 (like Sub_0801C56C, but only the bottom center collides with blocks)
bool32 Sub_0801C688(struct Enemy *enemy, const struct MapRect *area)
{
    s16 dx, dy;
    s16 x, y;
    struct MapRect rect;
    bool32 hit = FALSE;

    Sub_0801C2B4(enemy, &dx, &dy);
    Sub_0801C320(&enemy->body, &x, &y);
    Sub_08012B84(&rect, x, y, x, y);
    if (Sub_080149A8(enemy->gs, &rect, &dx, &dy))
        hit = TRUE;
    if (area != NULL && Sub_080130AC(&enemy->body, area, &dx, &dy) == TRUE)
        hit = TRUE;
    if (hit == TRUE)
        Sub_0801C258(enemy, dx, dy);
    else
        Sub_0801C1C8(enemy);
    return hit;
}

#define PIXELS_MOVED(pos, speed) ((((pos).fixed + (speed).fixed) >> 16) - ((pos).fixed >> 16))

// 0x0801C72C (walk along the ground)
bool32 Sub_0801C72C(struct Enemy *enemy, const struct MapRect *area)
{
    s16 dx, dy;
    struct EnemyVec speed;
    struct EnemyVec pos;
    struct MapRect rect;
    bool32 hit = FALSE;

    rect = enemy->body;
    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = 0;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->body.bottom << 16;
    if (Sub_0801541C(enemy->gs, &rect, &pos, &speed) == TRUE)
        hit = TRUE;
    dx = PIXELS_MOVED(pos.x, speed.x);
    dy = PIXELS_MOVED(pos.y, speed.y);
    if (area != NULL && Sub_080130AC(&rect, area, &dx, &dy) == TRUE)
        hit = TRUE;
    if (hit == TRUE)
    {
        enemy->fixedPos.x.part.frac = 0;
        Sub_0801C228(enemy, dx << 16);
    }
    else
    {
        Sub_0801C228(enemy, speed.x.fixed);
    }
    return hit;
}

// 0x0801C7E4
bool32 Sub_0801C7E4(struct Enemy *enemy, const struct MapRect *area)
{
    s16 dx, dy;
    struct EnemyVec speed;
    struct EnemyVec pos;
    struct MapRect rect;
    bool32 hit = FALSE;

    rect = enemy->body;
    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = enemy->speed.y.fixed;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->body.bottom << 16;
    if (Sub_08015694(enemy->gs, &rect, &pos, &speed) == TRUE)
        hit = TRUE;
    dx = PIXELS_MOVED(pos.x, speed.x);
    dy = PIXELS_MOVED(pos.y, speed.y);
    if (area != NULL && Sub_080130AC(&enemy->body, area, &dx, &dy) == TRUE)
        hit = TRUE;
    if (hit == TRUE)
        Sub_0801C258(enemy, dx, dy);
    else
        Sub_0801C1C8(enemy);
    return hit;
}

// 0x0801C88C (move through the air; TRUE once something stops the fall)
bool32 Sub_0801C88C(struct Enemy *enemy)
{
    struct EnemyVec speed;
    struct EnemyVec pos;

    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = enemy->speed.y.fixed;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->body.bottom << 16;
    if (Sub_08015694(enemy->gs, &enemy->body, &pos, &speed))
    {
        speed.y.fixed = enemy->speed.y.fixed;
        if (Sub_08015694(enemy->gs, &enemy->body, &pos, &speed))
        {
            s32 dx = PIXELS_MOVED(pos.x, speed.x);
            s32 dy = PIXELS_MOVED(pos.y, speed.y);

            Sub_0801C258(enemy, dx, dy);
            return TRUE;
        }
        enemy->speed.x.fixed = PIXELS_MOVED(pos.x, speed.x);
        enemy->fixedPos.x.part.frac = 0;
    }
    Sub_0801C1C8(enemy);
    return FALSE;
}

// 0x0801C920
bool32 Sub_0801C920(struct Enemy *enemy)
{
    struct EnemyVec speed;
    struct EnemyVec pos;

    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = enemy->speed.y.fixed;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->body.bottom << 16;
    if (Sub_080156E8(enemy->gs, &enemy->body, &pos, &speed))
    {
        speed.y.fixed = enemy->speed.y.fixed;
        if (Sub_08015694(enemy->gs, &enemy->body, &pos, &speed))
        {
            s32 dx = PIXELS_MOVED(pos.x, speed.x);
            s32 dy = PIXELS_MOVED(pos.y, speed.y);

            Sub_0801C258(enemy, dx, dy);
            return TRUE;
        }
        enemy->speed.x.fixed = PIXELS_MOVED(pos.x, speed.x);
        enemy->fixedPos.x.part.frac = 0;
    }
    Sub_0801C1C8(enemy);
    return FALSE;
}

// 0x0801C9B4 (fall; TRUE when landing)
bool32 Sub_0801C9B4(struct Enemy *enemy)
{
    struct EnemyVec speed;
    struct EnemyVec pos;

    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = enemy->speed.y.fixed;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->fixedPos.y.fixed + ((enemy->body.bottom - enemy->pos.y) << 16);
    if (Sub_080159B4(enemy->gs, &enemy->body, &pos, &speed))
    {
        speed.y.fixed = enemy->speed.y.fixed;
        if (Sub_080159B4(enemy->gs, &enemy->body, &pos, &speed))
        {
            s32 dx = PIXELS_MOVED(pos.x, speed.x);
            s32 dy = PIXELS_MOVED(pos.y, speed.y);

            Sub_0801C258(enemy, dx, dy);
            return TRUE;
        }
        enemy->speed.x.fixed = PIXELS_MOVED(pos.x, speed.x);
        enemy->fixedPos.x.part.frac = 0;
    }
    Sub_0801C1C8(enemy);
    return FALSE;
}

// 0x0801CA54
bool32 Sub_0801CA54(struct Enemy *enemy, const struct MapRect *area)
{
    s16 dx, dy;
    struct EnemyVec speed;
    struct EnemyVec pos;
    struct MapRect rect = enemy->body;
    bool32 hit = FALSE;

    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = enemy->speed.y.fixed;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->body.bottom << 16;
    if (Sub_080159B4(enemy->gs, &rect, &pos, &speed))
        hit = TRUE;
    dx = PIXELS_MOVED(pos.x, speed.x);
    dy = PIXELS_MOVED(pos.y, speed.y);
    if (area != NULL && Sub_080130AC(&enemy->body, area, &dx, &dy) == TRUE)
        hit = TRUE;
    if (hit == TRUE)
        Sub_0801C258(enemy, dx, dy);
    else
        Sub_0801C1C8(enemy);
    return hit;
}

// 0x0801CAFC (bounce three times while slowing down; TRUE when done)
bool32 Sub_0801CAFC(struct Enemy *enemy, u8 *bounces)
{
    s32 speedX;

    if (enemy->speed.x.fixed > 0)
    {
        enemy->speed.x.fixed -= 0xB000;
        if (enemy->speed.x.fixed < 0x20000)
            enemy->speed.x.fixed = 0x20000;
    }
    else
    {
        enemy->speed.x.fixed += 0xB000;
        if (enemy->speed.x.fixed > -0x20000)
            enemy->speed.x.fixed = -0x20000;
    }
    speedX = enemy->speed.x.fixed;
    enemy->fallSpeed += 0x10000;
    if (enemy->fallSpeed > 0x60000)
        enemy->fallSpeed = 0x60000;
    enemy->speed.y.fixed = enemy->fallSpeed;
    if (enemy->speed.y.fixed >= 0)
    {
        if (Sub_0801C9B4(enemy) == TRUE)
        {
            enemy->fallTimer = 0;
            enemy->fallSpeed = *bounces * 0x8000 - 0x38000;
            if (++*bounces == 3)
            {
                *bounces = 0;
                enemy->speed.x.fixed = 0;
                enemy->speed.y.fixed = 0;
                return TRUE;
            }
        }
    }
    else
    {
        Sub_0801C920(enemy);
    }
    enemy->speed.x.fixed = speedX;
    return FALSE;
}

// 0x0801CBA0 (same with higher bounces)
bool32 Sub_0801CBA0(struct Enemy *enemy, u8 *bounces)
{
    s32 speedX;

    if (enemy->speed.x.fixed > 0)
    {
        enemy->speed.x.fixed -= 0xB000;
        if (enemy->speed.x.fixed < 0x20000)
            enemy->speed.x.fixed = 0x20000;
    }
    else
    {
        enemy->speed.x.fixed += 0xB000;
        if (enemy->speed.x.fixed > -0x20000)
            enemy->speed.x.fixed = -0x20000;
    }
    speedX = enemy->speed.x.fixed;
    enemy->fallSpeed += 0x10000;
    if (enemy->fallSpeed > 0x60000)
        enemy->fallSpeed = 0x60000;
    enemy->speed.y.fixed = enemy->fallSpeed;
    if (enemy->speed.y.fixed >= 0)
    {
        if (Sub_0801C9B4(enemy) == TRUE)
        {
            enemy->fallTimer = 0;
            enemy->fallSpeed = *bounces * 0x8000 - 0x58000;
            if (++*bounces == 3)
            {
                *bounces = 0;
                enemy->speed.x.fixed = 0;
                enemy->speed.y.fixed = 0;
                return TRUE;
            }
        }
    }
    else
    {
        Sub_0801C920(enemy);
    }
    enemy->speed.x.fixed = speedX;
    return FALSE;
}

// 0x0801CC44 (start Sub_0801CAFC, away from the player)
void Sub_0801CC44(struct Enemy *enemy, u8 *bounces)
{
    struct MapOffset playerPos;
    s32 speedX;

    Sub_080117BC(enemy->gs, &playerPos);
    speedX = playerPos.x < enemy->pos.x ? 0x60000 : -0x60000;
    enemy->fallTimer = 0;
    enemy->fallSpeed = -0x40000;
    enemy->speed.x.fixed = speedX;
    enemy->speed.y.fixed = 0;
    enemy->fixedPos.x.part.pixel = enemy->pos.x;
    enemy->fixedPos.y.part.pixel = enemy->pos.y;
    *bounces = 0;
}

// 0x0801CC9C (start Sub_0801CBA0, away from the player)
void Sub_0801CC9C(struct Enemy *enemy, u8 *bounces)
{
    struct MapOffset playerPos;
    s32 speedX;

    Sub_080117BC(enemy->gs, &playerPos);
    speedX = playerPos.x < enemy->pos.x ? 0x60000 : -0x60000;
    enemy->fallTimer = 0;
    enemy->fallSpeed = -0x60000;
    enemy->speed.x.fixed = speedX;
    enemy->speed.y.fixed = 0;
    enemy->fixedPos.x.part.pixel = enemy->pos.x;
    enemy->fixedPos.y.part.pixel = enemy->pos.y;
    *bounces = 0;
}

// 0x0801CCF0 (bounce as described by a struct EnemyBounce; TRUE when done)
bool32 Sub_0801CCF0(struct Enemy *enemy, const struct EnemyBounce *bounce, u8 *bounces, u8 maxBounces)
{
    s32 speedX;

    if (enemy->speed.x.fixed > 0)
    {
        enemy->speed.x.fixed -= bounce->friction;
        if (enemy->speed.x.fixed < bounce->minSpeedX)
            enemy->speed.x.fixed = bounce->minSpeedX;
    }
    else
    {
        enemy->speed.x.fixed += bounce->friction;
        if (enemy->speed.x.fixed > -bounce->minSpeedX)
            enemy->speed.x.fixed = -bounce->minSpeedX;
    }
    speedX = enemy->speed.x.fixed;
    enemy->fallSpeed += bounce->gravity;
    if (enemy->fallSpeed > bounce->maxFallSpeed)
        enemy->fallSpeed = bounce->maxFallSpeed;
    enemy->speed.y.fixed = enemy->fallSpeed;
    if (enemy->speed.y.fixed >= 0)
    {
        if (Sub_0801C9B4(enemy) == TRUE)
        {
            enemy->fallTimer = 0;
            enemy->fallSpeed = bounce->jumpSpeed + bounce->jumpStep * (*bounces + 1);
            if (++*bounces == maxBounces)
            {
                *bounces = 0;
                enemy->speed.x.fixed = 0;
                enemy->speed.y.fixed = 0;
                return TRUE;
            }
        }
    }
    else
    {
        Sub_0801C88C(enemy);
    }
    enemy->speed.x.fixed = speedX;
    return FALSE;
}

// 0x0801CD90 (start Sub_0801CCF0; mode 1: away from the player, 2: backwards, others: right)
void Sub_0801CD90(struct Enemy *enemy, const struct EnemyBounce *bounce, u8 *bounces, s32 mode)
{
    struct MapOffset playerPos;
    s32 speedX;

    switch (mode)
    {
    case 1:
        Sub_080117BC(enemy->gs, &playerPos);
        if (playerPos.x < enemy->pos.x)
        {
            speedX = bounce->speedX;
            break;
        }
        speedX = -bounce->speedX;
        break;
    case 2:
        // FAKEMATCH: the other modes jump into this branch
        if (enemy->direction == 2)
        {
    case 0:
    default:
            speedX = bounce->speedX;
        }
        else
        {
            speedX = -bounce->speedX;
        }
        break;
    }
    enemy->fallTimer = 0;
    enemy->fallSpeed = bounce->jumpSpeed;
    enemy->speed.x.fixed = speedX;
    enemy->speed.y.fixed = 0;
    enemy->fixedPos.x.part.pixel = enemy->pos.x;
    enemy->fixedPos.y.part.pixel = enemy->pos.y;
    *bounces = 0;
}

// 0x0801CE04
void Sub_0801CE04(struct Enemy *enemy)
{
    enemy->fallSpeed = 0;
    enemy->fallTimer = 0;
}

// 0x0801CE10 (fall with gravity; TRUE when landing)
bool32 Sub_0801CE10(struct Enemy *enemy)
{
    Sub_08011CE4(&enemy->fallSpeed, &enemy->fallTimer);
    enemy->speed.y.fixed = enemy->fallSpeed;
    if (Sub_0801CA54(enemy, NULL) == TRUE)
    {
        Sub_0801CE04(enemy);
        enemy->speed.y.fixed = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x0801CE44
bool32 Sub_0801CE44(struct Enemy *enemy)
{
    Sub_08011CE4(&enemy->fallSpeed, &enemy->fallTimer);
    enemy->speed.y.fixed = enemy->fallSpeed;
    if (Sub_0801C9B4(enemy) == TRUE)
    {
        Sub_0801CE04(enemy);
        enemy->speed.y.fixed = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x0801CE78 (rise and fall with a given gravity; TRUE when landing)
bool32 Sub_0801CE78(struct Enemy *enemy, s32 maxFallSpeed, s32 gravity)
{
    enemy->fallSpeed += gravity;
    if (enemy->fallSpeed > maxFallSpeed)
        enemy->fallSpeed = maxFallSpeed;
    enemy->speed.y.fixed = enemy->fallSpeed;
    if (enemy->speed.y.fixed >= 0)
    {
        if (Sub_0801C9B4(enemy) == TRUE)
        {
            Sub_0801CE04(enemy);
            enemy->speed.y.fixed = 0;
            return TRUE;
        }
    }
    else
    {
        Sub_0801C88C(enemy);
    }
    return FALSE;
}

// 0x0801CEB8 (start a jump)
void Sub_0801CEB8(struct Enemy *enemy, s32 fallSpeed)
{
    Sub_0801CE04(enemy);
    enemy->fallSpeed = fallSpeed;
}

// 0x0801CECC
void Sub_0801CECC(struct Enemy *enemy)
{
    enemy->fixedPos.x.fixed = 0;
    enemy->fixedPos.y.fixed = 0;
    enemy->fixedPos.x.part.pixel = enemy->pos.x;
    enemy->fixedPos.y.part.pixel = enemy->pos.y;
}

// 0x0801CEE4
void Sub_0801CEE4(struct Enemy *enemy)
{
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
}

// 0x0801CEF8
const void *Sub_0801CEF8(s32 typeId)
{
    s32 index;

    if (typeId >= 210)
    {
        index = typeId - 210;
        return gEnemyData210[index];
    }
    if (typeId >= 140)
    {
        index = typeId - 140;
        return gEnemyData140[index];
    }
    if (typeId >= 135)
    {
        index = typeId - 135;
        return gEnemyData135[index];
    }
    if (typeId >= 10)
    {
        index = typeId - 10;
        return gEnemyData10[index];
    }
    return gEnemyData10[0];
}

// 0x0801CF50
void Sub_0801CF50(struct Enemy *enemy)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801B1C4(enemy);
}

// 0x0801CF68
void Sub_0801CF68(void)
{
}

// 0x0801CF6C
void Sub_0801CF6C(void)
{
}

// 0x0801CF70
u32 Sub_0801CF70(void)
{
    return 0;
}

// 0x0801CF74
u32 Sub_0801CF74(void)
{
    return 0;
}
