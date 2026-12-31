#ifndef GAME_H
#define GAME_H
#include <stdint.h>
enum { W=24,H=12, LEVEL_COUNT=12 };
enum { LEFT=1, RIGHT=2, JUMP=4 };
typedef struct { int x,y,up; } Bot;
typedef struct { char tiles[H][W]; Bot start[2]; int plate,gate,relay; int exit[2]; const char *name; } Level;
typedef struct { Bot b[2]; int latched, dead, won; unsigned cores; int ticks; } Game;
void level_load(int index,Level *l);
void game_reset(Game *g,const Level *l);
int gate_open(const Game *g,const Level *l);
void game_step(Game *g,const Level *l,unsigned a,unsigned b);
int save_read(const char *path);
int save_write(const char *path,int unlocked);
#endif
