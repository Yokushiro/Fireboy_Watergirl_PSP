#include "../src/game.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
typedef struct {Game g;int depth;} Node;
static Node queue[W*H*5+10];
static int move_to(Game *g,const Level*l,int bot,Point target,int airborne){
 unsigned char seen[W][H][5]={0};int head=0,tail=0;queue[tail++]=(Node){*g,0};
 const unsigned actions[]={0,LEFT,RIGHT,JUMP,LEFT|JUMP,RIGHT|JUMP};
 while(head<tail){
  Node n=queue[head++];Bot p=n.g.b[bot];
  if(p.x==target.x&&p.y==target.y&&(airborne||p.up==0)){*g=n.g;return n.depth;}
  for(unsigned i=0;i<sizeof actions/sizeof actions[0];i++){
   Game t=n.g;game_step(&t,l,bot==0?actions[i]:0,bot==1?actions[i]:0);
   if(t.dead)continue;
   Bot q=t.b[bot];if(q.x<0||q.x>=W||q.y<0||q.y>=H||q.up>=5)continue;
   if(seen[q.x][q.y][q.up])continue;
   seen[q.x][q.y][q.up]=1;
   assert(tail<(int)(sizeof queue/sizeof queue[0]));queue[tail++]=(Node){t,n.depth+1};
  }
 }
 return -1;
}
int main(void){
 Progress p;progress_init(&p);
 for(int i=0;i<LEVEL_COUNT;i++){
  Level l;Game g;level_load(i,&l);game_reset(&g,&l);assert(!gate_open(&g,&l,0));
  for(int j=0;j<l.gate_count;j++){
   Gate q=l.gates[j];int a=move_to(&g,&l,q.owner,q.plate,0);
   if(a<0)fprintf(stderr,"level %d gate %d plate impossible\n",i+1,j+1);
   assert(a>=0&&gate_open(&g,&l,j));
   int b=move_to(&g,&l,1-q.owner,q.relay,0);
   if(b<0)fprintf(stderr,"level %d gate %d relay impossible\n",i+1,j+1);
   assert(b>=0&&(g.latched&(1u<<j)));
  }
  for(int j=0;j<CORE_MAX;j++)if(!(g.cores&(1u<<j))){
   int got=move_to(&g,&l,1,l.core[j],1);
   if(got<0)fprintf(stderr,"level %d core %d at %d,%d unreachable\n",i+1,j+1,l.core[j].x,l.core[j].y);
   assert(got>=0&&(g.cores&(1u<<j)));
  }
  int d=move_to(&g,&l,1,l.exit[1],0);assert(d>=0);
  int c=move_to(&g,&l,0,l.exit[0],0);assert(c>=0&&g.won);
  assert(g.cores==7);
  progress_record(&p,i,&g,&l);assert(p.stars[i]==3&&p.best[i]>0);
  printf("%02d %-18s solved in %d ticks, %d gates\n",i+1,l.name,g.ticks,l.gate_count);
 }
 assert(p.finished&&p.unlocked==LEVEL_COUNT-1);
 const char*path="test-progress.dat";remove(path);remove("test-progress.dat.bak");
 Progress q;assert(!progress_load(path,&q));assert(q.unlocked==0);
 p.mute=1;p.solo=1;assert(progress_save(path,&p));assert(progress_load(path,&q));
 assert(q.finished&&q.mute&&q.solo&&q.unlocked==p.unlocked&&!memcmp(q.best,p.best,sizeof p.best)&&!memcmp(q.stars,p.stars,sizeof p.stars));
 assert(progress_save(path,&p));FILE*f=fopen(path,"wb");assert(f);fputs("corrupt",f);fclose(f);assert(progress_load(path,&q)&&q.finished);
 remove(path);remove("test-progress.dat.bak");assert(!progress_load(path,&q));
 Level l;Game g;level_load(1,&l);game_reset(&g,&l);g.b[0]=(Bot){7,10,0};game_step(&g,&l,0,0);game_step(&g,&l,0,0);assert(g.dead);
 level_load(4,&l);game_reset(&g,&l);g.b[0]=(Bot){6,10,0};game_step(&g,&l,RIGHT,0);assert(g.dead);
 puts("Campaign, death, records, settings, save and backup recovery passed.");return 0;
}
