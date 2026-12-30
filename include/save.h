#ifndef GUARD_SAVE_H
#define GUARD_SAVE_H

#include "global.h"
#include "game_state.h"

#define SAVE_SLOT_COUNT        3
#define SAVE_SLOT_MAGIC        0xFEEDCAFE
#define SAVE_DATA_MAGIC        0xDEADBEEF

// SaveData.bonusKeyA / bonusKeyB while the bonus item is unlocked
#define SAVE_BONUS_KEY_A       0x3B29
#define SAVE_BONUS_KEY_B       0x49F4

// SaveProgress.clearKeyA / clearKeyB of a finished game
#define SAVE_CLEAR_KEY_A       0x240A
#define SAVE_CLEAR_KEY_B       0xAC01

// SaveProgress.unk48 has one bit per completed area
#define SAVE_AREA_COUNT        11
#define SAVE_FINAL_AREA_BIT    (1 << 10)

#define SRAM_SAVE_SIZE         0x4000      // distance between the two copies of SaveData

// gSaveMode
#define SAVE_MODE_DISABLED     2

// gSaveCopyState: which copies of the save data are good
enum
{
    SAVE_COPIES_OK,
    SAVE_COPIES_FIRST_ONLY,
    SAVE_COPIES_SECOND_ONLY,
    SAVE_COPIES_NONE
};

// The part of struct GameState that is saved (from itemKeysA on)
struct SaveProgress
{
    /* 0x00 */ u8 itemKeysA[32];
    /* 0x20 */ u16 clearKeyA;
    /* 0x22 */ u8 unk22[2];
    /* 0x24 */ u8 energyTanks;
    /* 0x25 */ u8 unk25[0x20];
    /* 0x45 */ u8 unk45;
    /* 0x46 */ u8 unk46;
    /* 0x47 */ u8 unk47;
    /* 0x48 */ u32 unk48;
    /* 0x4C */ u8 unk4C[0x6F];
    /* 0xBB */ u8 running;
    /* 0xBC */ u8 unkBC;
    /* 0xBE */ u16 clearKeyB;
    /* 0xC0 */ u8 unkC0[0x28];
};

struct SaveSlot
{
    /* 0x00 */ u16 checksum;
    /* 0x04 */ struct SaveProgress progress;
    /* 0xEC */ u8 map;
    /* 0xED */ u8 entrance;
    /* 0xF0 */ u32 magic;
};

struct SaveData
{
    /* 0x000 */ struct SaveSlot slots[SAVE_SLOT_COUNT];
    /* 0x2DC */ u16 bonusKeyA;
    /* 0x2DE */ u8 currentSlot;
    /* 0x2DF */ u8 language;
    /* 0x2E0 */ u8 unk2E0;
    /* 0x2E2 */ u16 bonusKeyB;
    /* 0x2E4 */ u32 magic;
    /* 0x2E8 */ u16 checksum;
};

extern struct SaveData gSaveData;                           // 0x030012B0
extern u32 gSaveCopyState;                                  // 0x020358C4
extern u32 gSaveMode;                                       // 0x020358C8
extern struct SaveData *gSave;                              // 0x020358CC
extern struct SaveSlot gCheckpoint;                         // 0x020358D0

u32 Sub_0802C010(void);
u32 Sub_0802C04C(void);
u32 Sub_0802C0B4(void);
u32 Sub_0802C0E8(u8 slot);
void Sub_0802C128(void);
void Sub_0802C16C(void);
void Sub_0802C19C(struct SaveSlot *slot);
bool32 Sub_0802C1F0(struct SaveSlot *slot);
bool32 Sub_0802C22C(struct SaveSlot *slot);
bool32 Sub_0802C264(struct SaveData *save, u16 *outChecksum);
void Sub_0802C2AC(struct SaveData *save);
void Sub_0802C2D8(u8 slot);
u32 Sub_0802C2F4(u8 src, u8 dest);
u32 Sub_0802C33C(u8 slot);
u32 Sub_0802C384(u8 *sram, const struct SaveData *save);
u32 Sub_0802C3CC(const u8 *sram, struct SaveData *save);
u32 Sub_0802C3F8(u32 copy, struct SaveData *save);
u32 Sub_0802C40C(struct SaveData *save);
u32 Sub_0802C444(u32 copy, const struct SaveData *save);
u32 Sub_0802C458(const struct SaveData *save);
u32 Sub_0802C49C(u32 (*func)(void));
u32 Sub_0802C4D0(void);
void Sub_0802C59C(void);
u32 Sub_0802C5B8(void);
void Sub_0802C608(void);
u32 Sub_0802C624(void);
u8 Sub_0802C630(u8 slot);
u8 Sub_0802C648(u8 slot);
u8 Sub_0802C660(u8 slot);
u8 Sub_0802C678(u8 slot);
u8 Sub_0802C690(u8 slot);
bool32 Sub_0802C6A8(u8 slot);
s32 Sub_0802C6E4(u8 slot);
bool32 Sub_0802C730(u8 slot);
u8 Sub_0802C760(void);
void Sub_0802C780(void);
u8 Sub_0802C7E8(void);
u8 Sub_0802C7FC(void);
bool32 Sub_0802C810(void);
u8 Sub_0802C84C(void);

#endif // GUARD_SAVE_H
