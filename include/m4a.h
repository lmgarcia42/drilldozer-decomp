#ifndef GUARD_M4A_H
#define GUARD_M4A_H

#include "global.h"

// Nintendo AGB MusicPlayer2000 ("m4a" / "Sappy") sound driver.
// Struct, field and function names follow the conventions used by the pret
// projects. The "PokemonCry" block is part of this library revision and is
// linked into Drill Dozer unchanged, so its customary names are kept.

// ASCII encoding of 'Smsh' in reverse: marks an initialised, unlocked struct.
#define ID_NUMBER 0x68736D53

#define PCM_DMA_BUF_SIZE         1584
#define MAX_DIRECTSOUND_CHANNELS 12
#define MAX_POKEMON_CRIES        2

// m4aSoundMode argument
#define SOUND_MODE_REVERB_VAL   0x0000007F
#define SOUND_MODE_REVERB_SET   0x00000080
#define SOUND_MODE_MAXCHN       0x00000F00
#define SOUND_MODE_MAXCHN_SHIFT 8
#define SOUND_MODE_MASVOL       0x0000F000
#define SOUND_MODE_MASVOL_SHIFT 12
#define SOUND_MODE_FREQ_13379   0x00040000
#define SOUND_MODE_FREQ         0x000F0000
#define SOUND_MODE_FREQ_SHIFT   16
#define SOUND_MODE_DA_BIT_8     0x00900000
#define SOUND_MODE_DA_BIT       0x00B00000
#define SOUND_MODE_DA_BIT_SHIFT 14

// Channel status flags
#define SOUND_CHANNEL_SF_START       0x80
#define SOUND_CHANNEL_SF_STOP        0x40
#define SOUND_CHANNEL_SF_IEC         0x04
#define SOUND_CHANNEL_SF_ENV         0x03
#define SOUND_CHANNEL_SF_ENV_ATTACK  0x03
#define SOUND_CHANNEL_SF_ENV_DECAY   0x02
#define SOUND_CHANNEL_SF_ENV_SUSTAIN 0x01
#define SOUND_CHANNEL_SF_ENV_RELEASE 0x00
#define SOUND_CHANNEL_SF_ON (SOUND_CHANNEL_SF_START | SOUND_CHANNEL_SF_STOP | SOUND_CHANNEL_SF_IEC | SOUND_CHANNEL_SF_ENV)

#define CGB_CHANNEL_MO_PIT   0x02
#define CGB_CHANNEL_MO_VOL   0x01
#define CGB_NRx2_ENV_DIR_INC 0x08

#define TONEDATA_TYPE_FIX 0x08

// Track flags
#define MPT_FLG_VOLSET 0x01
#define MPT_FLG_VOLCHG 0x03
#define MPT_FLG_PITSET 0x04
#define MPT_FLG_PITCHG 0x0C
#define MPT_FLG_START  0x40
#define MPT_FLG_EXIST  0x80

// Music player status
#define MUSICPLAYER_STATUS_TRACK 0x0000FFFF
#define MUSICPLAYER_STATUS_PAUSE 0x80000000

// fadeOV: volume in the upper bits, two flags in the lower ones
#define TEMPORARY_FADE 0x0001
#define FADE_IN        0x0002
#define FADE_VOL_MAX   64
#define FADE_VOL_SHIFT 2

struct WaveData
{
    u16 type;
    u8 padding;
    u8 status;
    u32 freq;
    u32 loopStart;
    u32 size;
    s8 data[1];
};

struct ToneData
{
    u8 type;
    u8 key;
    u8 length;
    u8 pan_sweep;
    struct WaveData *wav;
    u8 attack;
    u8 decay;
    u8 sustain;
    u8 release;
};

struct MusicPlayerInfo;
struct MusicPlayerTrack;

struct CgbChannel
{
    /*0x00*/ u8 statusFlags;
    /*0x01*/ u8 type;
    /*0x02*/ u8 rightVolume;
    /*0x03*/ u8 leftVolume;
    /*0x04*/ u8 attack;
    /*0x05*/ u8 decay;
    /*0x06*/ u8 sustain;
    /*0x07*/ u8 release;
    /*0x08*/ u8 key;
    /*0x09*/ u8 envelopeVolume;
    /*0x0A*/ u8 envelopeGoal;
    /*0x0B*/ u8 envelopeCounter;
    /*0x0C*/ u8 pseudoEchoVolume;
    /*0x0D*/ u8 pseudoEchoLength;
    /*0x0E*/ u8 unk_0E[2];
    /*0x10*/ u8 gateTime;
    /*0x11*/ u8 midiKey;
    /*0x12*/ u8 velocity;
    /*0x13*/ u8 priority;
    /*0x14*/ u8 rhythmPan;
    /*0x15*/ u8 unk_15[4];
    /*0x19*/ u8 sustainGoal;
    /*0x1A*/ u8 n4;
    /*0x1B*/ u8 pan;
    /*0x1C*/ u8 panMask;
    /*0x1D*/ u8 modify;
    /*0x1E*/ u8 length;
    /*0x1F*/ u8 sweep;
    /*0x20*/ u32 frequency;
    /*0x24*/ u32 *wavePointer;
    /*0x28*/ u32 *currentPointer;
    /*0x2C*/ struct MusicPlayerTrack *track;
    /*0x30*/ void *prevChannelPointer;
    /*0x34*/ void *nextChannelPointer;
    /*0x38*/ u8 unk_38[8];
}; // size 0x40

struct SoundChannel
{
    /*0x00*/ u8 statusFlags;
    /*0x01*/ u8 type;
    /*0x02*/ u8 rightVolume;
    /*0x03*/ u8 leftVolume;
    /*0x04*/ u8 attack;
    /*0x05*/ u8 decay;
    /*0x06*/ u8 sustain;
    /*0x07*/ u8 release;
    /*0x08*/ u8 key;
    /*0x09*/ u8 envelopeVolume;
    /*0x0A*/ u8 envelopeVolumeRight;
    /*0x0B*/ u8 envelopeVolumeLeft;
    /*0x0C*/ u8 pseudoEchoVolume;
    /*0x0D*/ u8 pseudoEchoLength;
    /*0x0E*/ u8 unk_0E[2];
    /*0x10*/ u8 gateTime;
    /*0x11*/ u8 midiKey;
    /*0x12*/ u8 velocity;
    /*0x13*/ u8 priority;
    /*0x14*/ u8 rhythmPan;
    /*0x15*/ u8 unk_15[3];
    /*0x18*/ u32 count;
    /*0x1C*/ u32 fw;
    /*0x20*/ u32 frequency;
    /*0x24*/ struct WaveData *wav;
    /*0x28*/ s8 *currentPointer;
    /*0x2C*/ struct MusicPlayerTrack *track;
    /*0x30*/ void *prevChannelPointer;
    /*0x34*/ void *nextChannelPointer;
    /*0x38*/ u8 unk_38[8];
}; // size 0x40

typedef void (*MPlayFunc)();
typedef void (*PlyNoteFunc)(u32, struct MusicPlayerInfo *, struct MusicPlayerTrack *);
typedef void (*CgbSoundFunc)(void);
typedef void (*CgbOscOffFunc)(u8);
typedef u32 (*MidiKeyToCgbFreqFunc)(u8, u8, u8);
typedef void (*ExtVolPitFunc)(void);
typedef void (*MPlayMainFunc)(struct MusicPlayerInfo *);
typedef void (*XcmdFunc)(struct MusicPlayerInfo *, struct MusicPlayerTrack *);

struct SoundInfo
{
    /*0x000*/ u32 ident;
    /*0x004*/ vu8 pcmDmaCounter;
    /*0x005*/ u8 reverb;
    /*0x006*/ u8 maxChans;
    /*0x007*/ u8 masterVolume;
    /*0x008*/ u8 freq;
    /*0x009*/ u8 mode;
    /*0x00A*/ u8 c15; // periodically counts from 14 down to 0
    /*0x00B*/ u8 pcmDmaPeriod;
    /*0x00C*/ u8 maxLines;
    /*0x00D*/ u8 unk_0D[3];
    /*0x010*/ s32 pcmSamplesPerVBlank;
    /*0x014*/ s32 pcmFreq;
    /*0x018*/ s32 divFreq;
    /*0x01C*/ struct CgbChannel *cgbChans;
    /*0x020*/ MPlayMainFunc MPlayMainHead;
    /*0x024*/ struct MusicPlayerInfo *musicPlayerHead;
    /*0x028*/ CgbSoundFunc CgbSound;
    /*0x02C*/ CgbOscOffFunc CgbOscOff;
    /*0x030*/ MidiKeyToCgbFreqFunc MidiKeyToCgbFreq;
    /*0x034*/ MPlayFunc *MPlayJumpTable;
    /*0x038*/ PlyNoteFunc plynote;
    /*0x03C*/ ExtVolPitFunc ExtVolPit;
    /*0x040*/ u8 unk_40[16];
    /*0x050*/ struct SoundChannel chans[MAX_DIRECTSOUND_CHANNELS];
    /*0x350*/ s8 pcmBuffer[PCM_DMA_BUF_SIZE * 2];
}; // size 0xFB0

struct SongHeader
{
    u8 trackCount;
    u8 blockCount;
    u8 priority;
    u8 reverb;
    struct ToneData *tone;
    u8 *part[1];
};

// Song built in RAM by SetPokemonCryTone. Starts with a two-part SongHeader,
// followed by the command bytes of both parts.
struct PokemonCrySong
{
    /*0x00*/ u8 trackCount;
    /*0x01*/ u8 blockCount;
    /*0x02*/ u8 priority;
    /*0x03*/ u8 reverb;
    /*0x04*/ struct ToneData *tone;
    /*0x08*/ u8 *part[2];
    /*0x10*/ u8 unk_10;
    /*0x11*/ u8 part0;
    /*0x12*/ u8 tuneValue;
    /*0x13*/ u8 gotoCmd;
    /*0x14*/ u32 gotoTarget;
    /*0x18*/ u8 part1;
    /*0x19*/ u8 tuneValue2;
    /*0x1A*/ u8 cont[2];
    /*0x1C*/ u8 volCmd;
    /*0x1D*/ u8 volumeValue;
    /*0x1E*/ u8 unkCmd0D[2];
    /*0x20*/ u32 unkCmd0DParam;
    /*0x24*/ u8 xreleCmd[2];
    /*0x26*/ u8 releaseValue;
    /*0x27*/ u8 panCmd;
    /*0x28*/ u8 panValue;
    /*0x29*/ u8 tieCmd;
    /*0x2A*/ u8 tieKeyValue;
    /*0x2B*/ u8 tieVelocityValue;
    /*0x2C*/ u8 unkCmd0C[2];
    /*0x2E*/ u16 unkCmd0CParam;
    /*0x30*/ u8 end[2];
}; // size 0x34

struct MusicPlayerTrack
{
    /*0x00*/ u8 flags;
    /*0x01*/ u8 wait;
    /*0x02*/ u8 patternLevel;
    /*0x03*/ u8 repN;
    /*0x04*/ u8 gateTime;
    /*0x05*/ u8 key;
    /*0x06*/ u8 velocity;
    /*0x07*/ u8 runningStatus;
    /*0x08*/ u8 keyM;
    /*0x09*/ u8 pitM;
    /*0x0A*/ s8 keyShift;
    /*0x0B*/ s8 keyShiftX;
    /*0x0C*/ s8 tune;
    /*0x0D*/ u8 pitX;
    /*0x0E*/ s8 bend;
    /*0x0F*/ u8 bendRange;
    /*0x10*/ u8 volMR;
    /*0x11*/ u8 volML;
    /*0x12*/ u8 vol;
    /*0x13*/ u8 volX;
    /*0x14*/ s8 pan;
    /*0x15*/ s8 panX;
    /*0x16*/ s8 modM;
    /*0x17*/ u8 mod;
    /*0x18*/ u8 modT;
    /*0x19*/ u8 lfoSpeed;
    /*0x1A*/ u8 lfoSpeedC;
    /*0x1B*/ u8 lfoDelay;
    /*0x1C*/ u8 lfoDelayC;
    /*0x1D*/ u8 priority;
    /*0x1E*/ u8 pseudoEchoVolume;
    /*0x1F*/ u8 pseudoEchoLength;
    /*0x20*/ struct SoundChannel *chan;
    /*0x24*/ struct ToneData tone;
    /*0x30*/ u8 unk_30[10];
    /*0x3A*/ u16 unk_3A;
    /*0x3C*/ u32 unk_3C;
    /*0x40*/ u8 *cmdPtr;
    /*0x44*/ u8 *patternStack[3];
}; // size 0x50

struct MusicPlayerInfo
{
    /*0x00*/ struct SongHeader *songHeader;
    /*0x04*/ u32 status;
    /*0x08*/ u8 trackCount;
    /*0x09*/ u8 priority;
    /*0x0A*/ u8 cmd;
    /*0x0B*/ u8 unk_B;
    /*0x0C*/ u32 clock;
    /*0x10*/ u8 unk_10[8];
    /*0x18*/ u8 *memAccArea;
    /*0x1C*/ u16 tempoD;
    /*0x1E*/ u16 tempoU;
    /*0x20*/ u16 tempoI;
    /*0x22*/ u16 tempoC;
    /*0x24*/ u16 fadeOI;
    /*0x26*/ u16 fadeOC;
    /*0x28*/ u16 fadeOV;
    /*0x2C*/ struct MusicPlayerTrack *tracks;
    /*0x30*/ struct ToneData *tone;
    /*0x34*/ u32 ident;
    /*0x38*/ MPlayMainFunc MPlayMainNext;
    /*0x3C*/ struct MusicPlayerInfo *musicPlayerNext;
}; // size 0x40

struct MusicPlayer
{
    struct MusicPlayerInfo *info;
    struct MusicPlayerTrack *track;
    u8 unk_8;
    u16 unk_A;
};

struct Song
{
    struct SongHeader *header;
    u16 ms;
    u16 me;
};

// Absolute symbols: their address is the value.
extern char gNumMusicPlayers[];
extern char gMaxLines[];
#define NUM_MUSIC_PLAYERS ((u16)gNumMusicPlayers)
#define MAX_LINES ((u32)gMaxLines)

// IWRAM
extern u8 SoundMainRAM_Buffer[0x800];
extern struct SoundInfo gSoundInfo;
extern struct PokemonCrySong gPokemonCrySongs[MAX_POKEMON_CRIES];
extern struct MusicPlayerInfo gPokemonCryMusicPlayers[MAX_POKEMON_CRIES];
extern MPlayFunc gMPlayJumpTable[36];
extern struct CgbChannel gCgbChans[4];
extern struct MusicPlayerTrack gPokemonCryTracks[MAX_POKEMON_CRIES * 2];
extern struct PokemonCrySong gPokemonCrySong;
extern u8 gMPlayMemAccArea[0x10];

// ROM tables
extern const u8 gScaleTable[];
extern const u32 gFreqTable[];
extern const u16 gPcmSamplesPerVBlankTable[];
extern const u8 gCgbScaleTable[];
extern const s16 gCgbFreqTable[];
extern const u8 gNoiseTable[];
extern const u8 gCgb3Vol[];
extern const struct PokemonCrySong gPokemonCrySongTemplate;
extern const XcmdFunc gXcmdTable[];
extern const struct MusicPlayer gMPlayTable[];
extern const struct Song gSongTable[];

// Hand-written assembly half of the driver (0x080F5EE0..0x080F6E60)
u32 umul3232H32(u32 multiplier, u32 multiplicand);
void SoundMain(void);
void SoundMainRAM(void);
void MPlayJumpTableCopy(MPlayFunc *mplayJumpTable);
void MPlayMain(struct MusicPlayerInfo *mplayInfo);
void TrackStop(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void ply_note(u32 note_cmd, struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void ply_endtie(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void ply_lfos(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void ply_mod(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);

// libc / BIOS
void *memcpy(void *dest, const void *src, u32 size);
void CpuSet(const void *src, void *dest, u32 control);

// m4a.c
u32 MidiKeyToFreq(struct WaveData *wav, u8 key, u8 fineAdjust);
void UnusedDummyFunc(void);
void MPlayContinue(struct MusicPlayerInfo *mplayInfo);
void MPlayFadeOut(struct MusicPlayerInfo *mplayInfo, u16 speed);
void m4aSoundInit(void);
void m4aSoundMain(void);
void m4aSongNumStart(u16 n);
void m4aSongNumStartOrChange(u16 n);
void m4aSongNumStartOrContinue(u16 n);
void m4aSongNumStop(u16 n);
void m4aSongNumContinue(u16 n);
void m4aMPlayAllStop(void);
void m4aMPlayContinue(struct MusicPlayerInfo *mplayInfo);
void m4aMPlayAllContinue(void);
void m4aMPlayFadeOut(struct MusicPlayerInfo *mplayInfo, u16 speed);
void m4aMPlayFadeOutTemporarily(struct MusicPlayerInfo *mplayInfo, u16 speed);
void m4aMPlayFadeIn(struct MusicPlayerInfo *mplayInfo, u16 speed);
void m4aMPlayImmInit(struct MusicPlayerInfo *mplayInfo);
void MPlayExtender(struct CgbChannel *cgbChans);
void MusicPlayerJumpTableCopy(void);
void ClearChain(void *x);
void Clear64byte(void *addr);
void SoundInit(struct SoundInfo *soundInfo);
void SampleFreqSet(u32 freq);
void m4aSoundMode(u32 mode);
void SoundClear(void);
void m4aSoundVSyncOff(void);
void m4aSoundVSyncOn(void);
void MPlayOpen(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *tracks, u8 trackCount);
void MPlayStart(struct MusicPlayerInfo *mplayInfo, struct SongHeader *songHeader);
void m4aMPlayStop(struct MusicPlayerInfo *mplayInfo);
void FadeOutBody(struct MusicPlayerInfo *mplayInfo);
void TrkVolPitSet(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
u32 MidiKeyToCgbFreq(u8 chanNum, u8 key, u8 fineAdjust);
void CgbOscOff(u8 chanNum);
void CgbModVol(struct CgbChannel *chan);
void CgbSound(void);
void m4aMPlayTempoControl(struct MusicPlayerInfo *mplayInfo, u16 tempo);
void m4aMPlayVolumeControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u16 volume);
void m4aMPlayPitchControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s16 pitch);
void m4aMPlayPanpotControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s8 pan);
void ClearModM(struct MusicPlayerTrack *track);
void m4aMPlayModDepthSet(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 modDepth);
void m4aMPlayLFOSpeedSet(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 lfoSpeed);
void ply_memacc(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void ply_xcmd(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void DummyFunc(void);
struct MusicPlayerInfo *SetPokemonCryTone(struct ToneData *tone);
void SetPokemonCryVolume(u8 val);
void SetPokemonCryPanpot(s8 val);
void SetPokemonCryPitch(s16 val);
void SetPokemonCryLength(u16 val);
void SetPokemonCryRelease(u8 val);
void SetPokemonCryProgress(u32 val);
bool32 IsPokemonCryPlaying(struct MusicPlayerInfo *mplayInfo);
void SetPokemonCryChorus(s8 val);
void SetPokemonCryStereo(u32 val);
void SetPokemonCryPriority(u8 val);

// Sound / DMA / timer registers
#define REG_NR10        (*(vu8 *)(REG_BASE + 0x060))
#define REG_NR11        (*(vu8 *)(REG_BASE + 0x062))
#define REG_NR12        (*(vu8 *)(REG_BASE + 0x063))
#define REG_NR13        (*(vu8 *)(REG_BASE + 0x064))
#define REG_NR14        (*(vu8 *)(REG_BASE + 0x065))
#define REG_NR21        (*(vu8 *)(REG_BASE + 0x068))
#define REG_NR22        (*(vu8 *)(REG_BASE + 0x069))
#define REG_NR23        (*(vu8 *)(REG_BASE + 0x06C))
#define REG_NR24        (*(vu8 *)(REG_BASE + 0x06D))
#define REG_NR30        (*(vu8 *)(REG_BASE + 0x070))
#define REG_NR31        (*(vu8 *)(REG_BASE + 0x072))
#define REG_NR32        (*(vu8 *)(REG_BASE + 0x073))
#define REG_NR33        (*(vu8 *)(REG_BASE + 0x074))
#define REG_NR34        (*(vu8 *)(REG_BASE + 0x075))
#define REG_NR41        (*(vu8 *)(REG_BASE + 0x078))
#define REG_NR42        (*(vu8 *)(REG_BASE + 0x079))
#define REG_NR43        (*(vu8 *)(REG_BASE + 0x07C))
#define REG_NR44        (*(vu8 *)(REG_BASE + 0x07D))
#define REG_SOUNDCNT_L  (*(vu16 *)(REG_BASE + 0x080))
#define REG_NR50        (*(vu8 *)(REG_BASE + 0x080))
#define REG_NR51        (*(vu8 *)(REG_BASE + 0x081))
#define REG_SOUNDCNT_H  (*(vu16 *)(REG_BASE + 0x082))
#define REG_SOUNDCNT_X  (*(vu16 *)(REG_BASE + 0x084))
#define REG_SOUNDBIAS_H (*(vu8 *)(REG_BASE + 0x089))
#define REG_WAVE_RAM0   (*(vu32 *)(REG_BASE + 0x090))
#define REG_WAVE_RAM1   (*(vu32 *)(REG_BASE + 0x094))
#define REG_WAVE_RAM2   (*(vu32 *)(REG_BASE + 0x098))
#define REG_WAVE_RAM3   (*(vu32 *)(REG_BASE + 0x09C))
#define REG_FIFO_A      (*(vu32 *)(REG_BASE + 0x0A0))
#define REG_FIFO_B      (*(vu32 *)(REG_BASE + 0x0A4))
#define REG_DMA1SAD     (*(vu32 *)(REG_BASE + 0x0BC))
#define REG_DMA1DAD     (*(vu32 *)(REG_BASE + 0x0C0))
#define REG_DMA1CNT     (*(vu32 *)(REG_BASE + 0x0C4))
#define REG_DMA1CNT_H   (*(vu16 *)(REG_BASE + 0x0C6))
#define REG_DMA2SAD     (*(vu32 *)(REG_BASE + 0x0C8))
#define REG_DMA2DAD     (*(vu32 *)(REG_BASE + 0x0CC))
#define REG_DMA2CNT     (*(vu32 *)(REG_BASE + 0x0D0))
#define REG_DMA2CNT_H   (*(vu16 *)(REG_BASE + 0x0D2))
#define REG_TM0CNT_L    (*(vu16 *)(REG_BASE + 0x100))
#define REG_TM0CNT_H    (*(vu16 *)(REG_BASE + 0x102))

#define DMA_DEST_FIXED    0x0040
#define DMA_REPEAT        0x0200
#define DMA_32BIT         0x0400
#define DMA_START_SPECIAL 0x3000
#define DMA_ENABLE        0x8000
#define TIMER_ENABLE      0x0080

#define SOUND_INFO_PTR (*(struct SoundInfo **)0x03007FF0)

#define CPU_SET_SRC_FIXED 0x01000000
#define CPU_SET_32BIT     0x04000000
#define CpuCopy32(src, dest, size) CpuSet(src, dest, CPU_SET_32BIT | ((size) / 4 & 0x1FFFFF))
#define CpuFill32(value, dest, size)                                                         \
{                                                                                            \
    vu32 tmp = (vu32)(value);                                                                \
    CpuSet((void *)&tmp, dest, CPU_SET_32BIT | CPU_SET_SRC_FIXED | ((size) / 4 & 0x1FFFFF)); \
}

#endif // GUARD_M4A_H
