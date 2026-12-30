#ifndef GUARD_ENGINE_9280C_H
#define GUARD_ENGINE_9280C_H

#include "engine_9230c.h"

void Sub_0809280C(struct Enemy *enemy);
u32 Sub_08092864(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_08092888(struct Enemy *enemy);
void Sub_08092898(struct Enemy *enemy);
void Sub_080928A8(struct Enemy *enemy);
u32 Sub_080928DC(struct Enemy *enemy, struct GemWork *work);
u32 Sub_080928F8(struct Enemy *enemy, struct GemWork *work);
u32 Sub_080929B0(struct Enemy *enemy, struct GemWork *work);
u32 Sub_08092A34(struct Enemy *enemy, struct GemWork *work);
struct SpriteObj *Sub_08092AAC(struct Enemy *enemy, struct GemWork *work);
void Sub_08092B34(struct Enemy *enemy, struct GemWork *work, u32 anim);
void Sub_08092B4C(struct Enemy *enemy, struct GemWork *work, u32 freeze);
void Sub_08092BDC(struct Enemy *enemy, struct GemWork *work, u32 phase);
void Sub_08092BF0(struct Enemy *enemy, struct GemWork *work);
void Sub_08092C34(struct Enemy *enemy, struct GemWork *work, u32 freeze);

#endif // GUARD_ENGINE_9280C_H
