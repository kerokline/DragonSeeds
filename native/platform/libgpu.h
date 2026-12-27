#ifndef LIBGPU_H
#define LIBGPU_H
/*
 * The functions of LIBGPU that other parts of the platform layer call. The
 * functions with the prefix Psx_ are those that the game calls too.
 */
#include "psyq.h"

/*
 * The end of an ordering table. The library ends each table with two packets of
 * its own, and GsSortOt looks for them. The first one copies two pixels of the
 * VRAM on to themselves, and the second one has four empty commands.
 */
unsigned int LibGpu_EndLink(void);

/* The link in a packet tag, and a new link that keeps the count of words. */
#define PACKET_LINK(tag) ((tag) & 0xFFFFFFu)
#define PACKET_SET_LINK(tag, link) ((tag) = ((tag) & 0xFF000000u) | PACKET_LINK(link))

void Psx_ResetGraph(int mode);
void Psx_SetDispMask(int on);
int Psx_DrawSync(int mode);
int Psx_ClearImage(RECT *rect, int r, int g, int b);
int Psx_LoadImage(RECT *rect, unsigned int *data);
int Psx_StoreImage(RECT *rect, unsigned int *data);
int Psx_MoveImage(RECT *rect, int x, int y);
DISPENV *Psx_PutDispEnv(DISPENV *env);
DISPENV *Psx_SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);
void Psx_AddPrim(void *table, void *packet);
u16 Psx_GetTPage(int type, int mix, int x, int y);
u16 Psx_GetClut(int x, int y);
void Psx_SetSemiTrans(void *packet, int on);
void Psx_SetShadeTex(void *packet, int on);
void Psx_SetPolyFT4(void *packet);
void Psx_SetPolyG4(void *packet);
void Psx_SetPolyGT4(void *packet);
void Psx_SetDrawArea(unsigned int *packet, RECT *area);

/* These have no Psx_ name: only LIBGS calls them. */
DRAWENV *LibGpu_PutDrawEnv(DRAWENV *env);
void LibGpu_ClearOTagR(unsigned int *table, int count);
void LibGpu_DrawOTag(const void *table);

/* A function that gets each packet of Psx_AddPrim (smooth_battle.c). Null removes it. */
void LibGpu_SetPacketListener(void (*listener)(void *packet));

#endif
