#include "game.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct { const char *name; int plate,gate,relay; int gap1,gap2; int block1,block2; } Spec;
static const Spec specs[LEVEL_COUNT]={
 {"Arrival",4,10,14,0,0,0,0},
 {"Broken track",5,11,15,7,0,0,0},
 {"High voltage",4,9,16,12,0,0,0},
 {"Twin bridges",5,12,17,7,14,0,0},
 {"Foundry",4,11,16,0,0,7,13},
 {"Freight shaft",6,13,18,9,15,0,0},
 {"Switchyard",4,10,15,12,18,6,0},
 {"Pressure line",5,13,17,8,0,11,19},
 {"Relay vault",6,12,18,9,15,0,20},
 {"Signal tower",4,11,18,7,14,0,19},
 {"Core chamber",5,12,19,8,15,10,0},
 {"Last transmission",6,13,19,9,16,11,20}
};
void level_load(int index,Level *l){
 if(index<0||index>=LEVEL_COUNT)index=0;
 const Spec *s=&specs[index]; memset(l,0,sizeof *l);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)l->tiles[y][x]=(y==H-1||x==0||x==W-1)?'#':' ';
 l->name=s->name;l->plate=s->plate;l->gate=s->gate;l->relay=s->relay;l->exit[0]=21;l->exit[1]=22;
 l->start[0]=(Bot){2,10,0};l->start[1]=(Bot){3,10,0};
 if(s->gap1)l->tiles[11][s->gap1]=' ';
 if(s->gap2){l->tiles[11][s->gap2]=' ';if(index>=8)l->tiles[11][s->gap2+1]=' ';}
 if(s->block1)l->tiles[10][s->block1]='#';
 if(s->block2)l->tiles[10][s->block2]='#';
 // Each optional core occupies a distinct elevated tile.
 l->tiles[8][s->plate]='*';l->tiles[7][s->relay]='*';
}
void game_reset(Game *g,const Level *l){memset(g,0,sizeof *g);memcpy(g->b,l->start,sizeof g->b);}
int gate_open(const Game *g,const Level *l){return g->latched||(g->b[0].x==l->plate&&g->b[0].y==10);}
static int solid(const Level *l,int x,int y,int open){
 if(x<0||x>=W||y<0)return 1;
 if(y>=H)return 0;
 return l->tiles[y][x]=='#'||(x==l->gate&&!open);
}
static void advance(Bot *b,const Level *l,int open,unsigned input,int jump){
 int dx=((input&RIGHT)!=0)-((input&LEFT)!=0);
 if((input&JUMP)&&!b->up&&solid(l,b->x,b->y+1,open))b->up=jump;
 if(dx&&!solid(l,b->x+dx,b->y,open))b->x+=dx;
 if(b->up){if(!solid(l,b->x,b->y-1,open)){b->y--;b->up--;}else b->up=0;}
 else if(!solid(l,b->x,b->y+1,open))b->y++;
}
void game_step(Game *g,const Level *l,unsigned a,unsigned b){
 if(g->dead||g->won)return;
 int open=gate_open(g,l);g->ticks++;
 advance(&g->b[0],l,open,a,2);advance(&g->b[1],l,open,b,3);
 for(int i=0;i<2;i++)if(g->b[i].y>=H){g->dead=1;return;}
 if(g->b[1].x==l->relay&&g->b[1].y==10)g->latched=1;
 for(int i=0;i<2;i++){if(g->b[i].x==l->plate&&g->b[i].y==8)g->cores|=1;if(g->b[i].x==l->relay&&g->b[i].y==7)g->cores|=2;}
 if(g->latched&&g->b[0].x==l->exit[0]&&g->b[1].x==l->exit[1]&&g->b[0].y==10&&g->b[1].y==10)g->won=1;
}
int save_read(const char *path){
 FILE *f=fopen(path,"rb");if(!f)return 0;
 unsigned char a[6];size_t n=fread(a,1,sizeof a,f);int extra=fgetc(f);fclose(f);
 return n==sizeof a&&extra==EOF&&!memcmp(a,"TRL1",4)&&a[4]<LEVEL_COUNT&&a[5]==(unsigned char)(a[4]^0xA7)?a[4]:0;
}
int save_write(const char *path,int unlocked){
 if(unlocked<0||unlocked>=LEVEL_COUNT)return 0;
 char tmp[256];if(snprintf(tmp,sizeof tmp,"%s.tmp",path)>=(int)sizeof tmp)return 0;
 FILE *f=fopen(tmp,"wb");if(!f)return 0;
 unsigned char a[6]={'T','R','L','1',(unsigned char)unlocked,(unsigned char)(unlocked^0xA7)};
 int ok=fwrite(a,1,sizeof a,f)==sizeof a;if(fclose(f)!=0)ok=0;
 if(ok&&rename(tmp,path)==0)return 1;
 // FAT on some PSP firmware does not replace existing entries on rename.
 if(ok){char backup[256];if(snprintf(backup,sizeof backup,"%s.bak",path)<(int)sizeof backup){
  remove(backup);if(rename(path,backup)==0){if(rename(tmp,path)==0){remove(backup);return 1;}rename(backup,path);}
 }}
 remove(tmp);return 0;
}
