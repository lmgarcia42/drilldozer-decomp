#ifndef GUARD_ENGINE_8E268_H
#define GUARD_ENGINE_8E268_H

#include "engine_8d2bc.h"

// Actions of the BG3 boss (see gUnk_083C0DD4). Each one keeps its progress in
// BgBoss.step and moves on to the next action with Sub_0808E268. Returning
// TRUE ends the boss.

void Sub_0808E268(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E278(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E330(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E3DC(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E444(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E49C(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E520(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E588(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E718(struct Enemy *enemy, struct BgBoss *boss, s32 kind);
bool32 Sub_0808E864(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808E970(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EB10(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EBFC(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EC00(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EC4C(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EC68(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EC78(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808ECE4(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808ED50(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EEC0(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808EF4C(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808F00C(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808F0B0(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808F110(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808F120(struct BgBoss *boss, u32 paletteMask, u16 color, s32 speed);
bool32 Sub_0808F190(struct Enemy *enemy, struct BgBoss *boss);

#endif // GUARD_ENGINE_8E268_H
