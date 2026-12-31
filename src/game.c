#include "game.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct { const char *name; int p1,g1,r1,o1,p2,g2,r2,o2; unsigned holes,blocks,spikes,ledges; int par; } Spec;
#define B(x) (1u<<(x))
static const Spec specs[LEVEL_COUNT]={
 {"First light",4,10,14,0,0,0,0,0,0,0,0, B(6)|B(16),95},
 {"Broken track",5,11,15,0,0,0,0,0,B(7),0,0,B(4)|B(15),98},
 {"Reverse current",4,9,16,1,0,0,0,0,B(12),0,0,B(6)|B(18),90},
 {"Workshop",5,12,17,0,0,0,0,0,0,B(7)|B(14),0,B(9)|B(19),105},
 {"Power surge",4,11,16,1,0,0,0,0,0,0,B(7)|B(13),B(5)|B(17),88},
 {"Freight lock",6,13,18,0,0,0,0,0,B(9)|B(15),B(6)|B(18),0,B(11)|B(20),110},
 {"Switchyard",4,8,10,0,13,16,19,1,0,0,0,B(5)|B(12)|B(21),78},
 {"Red conduit",4,9,11,1,13,16,19,0,B(6)|B(17),0,0,B(4)|B(12)|B(20),88},
 {"Double deck",4,8,10,0,12,16,19,0,0,B(4)|B(10)|B(12)|B(19),0,B(6)|B(14)|B(20),92},
 {"Fault line",5,9,11,1,13,17,20,1,B(7)|B(14)|B(18),0,0,B(4)|B(12)|B(21),95},
 {"Static garden",4,9,11,0,13,17,19,1,0,0,B(6)|B(15)|B(20),B(5)|B(12)|B(21),95},
 {"Cargo stacks",4,8,10,1,13,16,20,0,0,B(6)|B(10)|B(13)|B(18)|B(20),0,B(5)|B(12)|B(21),100},
 {"Deep fracture",4,8,11,0,13,17,21,1,B(5)|B(6)|B(14)|B(19),0,0,B(4)|B(12)|B(20),105},
 {"Blue chamber",5,9,11,1,13,17,19,0,B(7)|B(14),B(5)|B(13)|B(19),0,B(4)|B(12)|B(21),110},
 {"Thermal belts",4,8,10,0,13,17,20,1,0,B(12)|B(20),B(6)|B(15)|B(18),B(5)|B(13)|B(21),112},
 {"Core descent",4,9,11,1,13,17,20,0,B(6)|B(7)|B(15),B(4)|B(13)|B(20),0,B(5)|B(12)|B(21),115},
 {"Emergency route",4,8,10,0,13,17,20,1,B(6)|B(14)|B(15),B(4)|B(20),B(11)|B(18),B(5)|B(13)|B(21),120},
 {"Sunrise relay",4,9,11,1,13,17,20,0,B(6)|B(14)|B(19),B(4)|B(11)|B(13)|B(20),B(7)|B(15),B(5)|B(12)|B(21),125}
};
static Point ground(const Level*l,int x){int y=10;while(y>0&&l->tiles[y][x]=='#')y--;return (Point){x,y};}
static Gate make_gate(const Level*l,int p,int x,int r,int owner){return (Gate){ground(l,p),ground(l,r),x,owner};}
static int height_at(int stage,int x){
 // Hand-authored elevation bands. Each group uses a different skyline.
 switch(stage){
 case 0:return 0;
 case 1:return x>=12&&x<=16?1:0;
 case 2:return x>=6&&x<=8?1:x>=14&&x<=18?1:0;
 case 3:return x>=9&&x<=13?1:x>=14&&x<=18?2:x>=19?1:0;
 case 4:return x>=2&&x<=5?1:x>=10&&x<=14?1:0;
 case 5:return x>=4&&x<=8?1:x>=10&&x<=14?2:x>=16&&x<=20?1:0;
 case 6:return x>=4&&x<=7?1:x>=8&&x<=13?2:x>=14&&x<=17?1:0;
 case 7:return x>=3&&x<=5?1:x>=8&&x<=13?2:x>=14&&x<=18?1:0;
 case 8:return x>=4&&x<=8?1:x>=9&&x<=12?2:x>=13&&x<=17?3:x>=18?2:0;
 case 9:return x<=5?2:x<=9?1:x<=13?0:x<=16?1:2;
 case 10:return x>=4&&x<=8?1:x>=9&&x<=12?2:x>=13&&x<=16?1:0;
 case 11:return x>=4&&x<=7?1:x>=8&&x<=11?2:x>=12&&x<=15?3:x>=16&&x<=19?2:1;
 case 12:return x<=5?3:x<=9?2:x<=13?1:x<=17?2:3;
 case 13:return x<=5?1:x<=9?2:x<=13?3:x<=17?2:1;
 case 14:return x<=5?0:x<=9?1:x<=13?2:x<=17?3:4;
 case 15:return x<=5?4:x<=9?3:x<=13?2:x<=17?1:0;
 case 16:return x<=5?1:x<=9?2:x<=13?3:x<=17?4:3;
 case 17:return x<=5?1:x<=9?2:x<=13?3:x<=17?4:5;
 default:return 0;
 }
}
void level_load(int index,Level*l){
 if(index<0||index>=LEVEL_COUNT)index=0;
 const Spec*s=&specs[index];memset(l,0,sizeof *l);
 for(int y=0;y<H;y++)for(int x=0;x<W;x++)l->tiles[y][x]=(y==H-1||x==0||x==W-1)?'#':' ';
 l->name=s->name;l->zone=index/6;l->par=s->par;
 for(int x=1;x<W-1;x++){
  int height=height_at(index,x);
  if(s->holes&B(x)){for(int y=0;y<H;y++)l->tiles[y][x]=' ';continue;}
  if(s->blocks&B(x))height++;
  for(int y=H-1-height;y<H;y++)l->tiles[y][x]='#';
  if(s->spikes&B(x))l->tiles[H-2-height][x]='^';
 }
 Point a=ground(l,2),b=ground(l,3);l->start[0]=(Bot){a.x,a.y,0};l->start[1]=(Bot){b.x,b.y,0};
 l->gate_count=s->g2?2:1;l->gates[0]=make_gate(l,s->p1,s->g1,s->r1,s->o1);
 if(s->g2)l->gates[1]=make_gate(l,s->p2,s->g2,s->r2,s->o2);
 l->exit[0]=ground(l,21);l->exit[1]=ground(l,22);
 // Suspended maintenance platforms and optional data cores.
 int n=0;
 for(int x=2;x<22&&n<CORE_MAX;x++)if(s->ledges&B(x)){
  Point h=ground(l,x);int y=h.y-2+(n%2);
  if(y<1)y=1;
  int conflict=0;for(int j=0;j<l->gate_count;j++)if(l->gates[j].plate.x==x||l->gates[j].relay.x==x)conflict=1;
  if(conflict)l->core[n++]=(Point){x,h.y-2};
  else {l->tiles[y][x]='#';l->core[n++]=(Point){x,y-1};}
 }
 for(int x=3;x<W-2&&n<CORE_MAX;x+=3){
  int skip=0;for(int j=0;j<l->gate_count;j++)if(l->gates[j].x==x)skip=1;
  for(int j=0;j<n;j++)if(l->core[j].x==x)skip=1;
  if(!skip&&l->tiles[11][x]=='#'){Point h=ground(l,x);if(h.y>=2)l->core[n++]=(Point){x,h.y-2};}
 }
}
void game_reset(Game*g,const Level*l){memset(g,0,sizeof *g);memcpy(g->b,l->start,sizeof g->b);}
static int at(Bot b,Point p){return b.x==p.x&&b.y==p.y;}
int gate_open(const Game*g,const Level*l,int i){
 if(i<0||i>=l->gate_count)return 1;
 Gate a=l->gates[i];return (g->latched&B(i))||at(g->b[a.owner],a.plate);
}
static int solid(const Level*l,int x,int y,unsigned open){
 if(x<0||x>=W||y<0)return 1;
 if(y>=H)return 0;
 if(l->tiles[y][x]=='#')return 1;
 for(int i=0;i<l->gate_count;i++)if(x==l->gates[i].x&&!(open&B(i)))return 1;
 return 0;
}
static void advance(Bot*b,const Level*l,unsigned open,unsigned input,int jump){
 int dx=((input&RIGHT)!=0)-((input&LEFT)!=0);
 if((input&JUMP)&&!b->up&&solid(l,b->x,b->y+1,open))b->up=jump;
 if(dx&&!solid(l,b->x+dx,b->y,open))b->x+=dx;
 if(b->up){if(!solid(l,b->x,b->y-1,open)){b->y--;b->up--;}else b->up=0;}
 else if(!solid(l,b->x,b->y+1,open))b->y++;
}
void game_step(Game*g,const Level*l,unsigned a,unsigned b){
 if(g->dead||g->won)return;
 unsigned open=0;for(int i=0;i<l->gate_count;i++)if(gate_open(g,l,i))open|=B(i);
 g->ticks++;advance(&g->b[0],l,open,a,2);advance(&g->b[1],l,open,b,3);
 for(int i=0;i<2;i++)if(g->b[i].y>=H||l->tiles[g->b[i].y][g->b[i].x]=='^'){g->dead=1;return;}
 for(int i=0;i<l->gate_count;i++)if(at(g->b[1-l->gates[i].owner],l->gates[i].relay))g->latched|=B(i);
 for(int i=0;i<2;i++)for(int j=0;j<CORE_MAX;j++)if(at(g->b[i],l->core[j]))g->cores|=B(j);
 if(g->latched==B(l->gate_count)-1&&at(g->b[0],l->exit[0])&&at(g->b[1],l->exit[1]))g->won=1;
}
int game_stars(const Game*g,const Level*l){return !g->won?0:1+(g->ticks<=l->par)+(g->cores==B(CORE_MAX)-1);}
void progress_init(Progress*p){memset(p,0,sizeof *p);}
enum { SAVE_SIZE=8+LEVEL_COUNT*3+4 };
static uint32_t checksum(const unsigned char*a,size_t n){uint32_t h=2166136261u;for(size_t i=0;i<n;i++)h=(h^a[i])*16777619u;return h;}
static int read_one(const char*path,Progress*p){
 FILE*f=fopen(path,"rb");if(!f)return 0;
 unsigned char a[SAVE_SIZE];size_t n=fread(a,1,sizeof a,f);int extra=fgetc(f);fclose(f);
 if(n==6&&extra==EOF&&!memcmp(a,"TRL1",4)&&a[4]<12&&a[5]==(unsigned char)(a[4]^0xA7)){progress_init(p);p->unlocked=a[4];return 1;}
 if(n!=sizeof a||extra!=EOF||memcmp(a,"TRL2",4)||a[4]>=LEVEL_COUNT||a[5]>1||a[6]>1||a[7]>1)return 0;
 uint32_t c=checksum(a,SAVE_SIZE-4);for(int i=0;i<4;i++)if(a[SAVE_SIZE-4+i]!=(unsigned char)(c>>(8*i)))return 0;
 Progress q;progress_init(&q);q.unlocked=a[4];q.finished=a[5];q.mute=a[6];q.solo=a[7];
 for(int i=0;i<LEVEL_COUNT;i++){q.best[i]=a[8+i*3]|(uint16_t)a[9+i*3]<<8;q.stars[i]=a[10+i*3];if(q.stars[i]>3)return 0;}
 *p=q;return 1;
}
int progress_load(const char*path,Progress*p){
 progress_init(p);if(read_one(path,p))return 1;
 char backup[256];if(snprintf(backup,sizeof backup,"%s.bak",path)<(int)sizeof backup&&read_one(backup,p))return 1;
 return 0;
}
int progress_save(const char*path,const Progress*p){
 if(p->unlocked<0||p->unlocked>=LEVEL_COUNT||p->mute<0||p->mute>1||p->solo<0||p->solo>1||p->finished<0||p->finished>1)return 0;
 char tmp[256],backup[256];
 if(snprintf(tmp,sizeof tmp,"%s.tmp",path)>=(int)sizeof tmp||snprintf(backup,sizeof backup,"%s.bak",path)>=(int)sizeof backup)return 0;
 unsigned char a[SAVE_SIZE]={ 'T','R','L','2',(unsigned char)p->unlocked,(unsigned char)p->finished,(unsigned char)p->mute,(unsigned char)p->solo };
 for(int i=0;i<LEVEL_COUNT;i++){if(p->stars[i]>3)return 0;a[8+i*3]=p->best[i]&255;a[9+i*3]=p->best[i]>>8;a[10+i*3]=p->stars[i];}
 uint32_t c=checksum(a,SAVE_SIZE-4);for(int i=0;i<4;i++)a[SAVE_SIZE-4+i]=(unsigned char)(c>>(8*i));
 FILE*f=fopen(tmp,"wb");if(!f)return 0;int ok=fwrite(a,1,sizeof a,f)==sizeof a;if(fclose(f)!=0)ok=0;
 if(!ok){remove(tmp);return 0;}
 remove(backup);int old=rename(path,backup)==0;
 if(rename(tmp,path)==0)return 1;
 if(old)rename(backup,path);
 remove(tmp);return 0;
}
void progress_record(Progress*p,int level,const Game*g,const Level*l){
 if(!g->won||level<0||level>=LEVEL_COUNT)return;
 int stars=game_stars(g,l);if(stars>p->stars[level])p->stars[level]=stars;
 int ticks=g->ticks>65535?65535:g->ticks;if(!p->best[level]||ticks<p->best[level])p->best[level]=ticks;
 if(level+1>p->unlocked&&level+1<LEVEL_COUNT)p->unlocked=level+1;
 if(level==LEVEL_COUNT-1)p->finished=1;
}
