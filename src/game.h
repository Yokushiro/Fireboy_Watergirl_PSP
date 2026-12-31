#ifndef GAME_H
#define GAME_H
#include <stdint.h>
enum { W=24,H=12, LEVEL_COUNT=18, GATE_MAX=2, CORE_MAX=3, STEP_FRAMES=6 };
enum { LEFT=1, RIGHT=2, JUMP=4 };
typedef struct { int x,y; } Point;
typedef struct { int x,y,up; } Bot;
typedef struct { Point plate,relay; int x,owner; } Gate;
typedef struct { char tiles[H][W]; Bot start[2]; Gate gates[GATE_MAX]; int gate_count; Point exit[2],core[CORE_MAX]; int zone,par; const char *name; } Level;
typedef struct { Bot b[2]; unsigned latched,cores; int dead,won,ticks; } Game;
typedef struct { uint16_t best[LEVEL_COUNT]; uint8_t stars[LEVEL_COUNT]; int unlocked,finished,mute,solo; } Progress;
void level_load(int index,Level *l);
void game_reset(Game *g,const Level *l);
int gate_open(const Game *g,const Level *l,int i);
void game_step(Game *g,const Level *l,unsigned a,unsigned b);
int game_stars(const Game*g,const Level*l);
void progress_init(Progress*p);
int progress_load(const char *path,Progress*p);
int progress_save(const char *path,const Progress*p);
void progress_record(Progress*p,int level,const Game*g,const Level*l);
#endif
