#include "../src/game.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
typedef struct {Game g;int depth;} Node;
static Node queue[W*H*5+10];
static int move_to(Game *g,const Level*l,int bot,int target){
 unsigned char seen[W][H][5]={0};int head=0,tail=0;queue[tail++]=(Node){*g,0};
 const unsigned actions[]={0,LEFT,RIGHT,JUMP,LEFT|JUMP,RIGHT|JUMP};
 while(head<tail){
  Node n=queue[head++];Bot p=n.g.b[bot];
  if(p.x==target&&p.y==10&&p.up==0){*g=n.g;return n.depth;}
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
 for(int i=0;i<LEVEL_COUNT;i++){
  Level l;Game g;level_load(i,&l);game_reset(&g,&l);assert(!gate_open(&g,&l));
  int a=move_to(&g,&l,0,l.plate);assert(a>=0&&gate_open(&g,&l));
  int b=move_to(&g,&l,1,l.relay);assert(b>=0&&g.latched);
  int c=move_to(&g,&l,0,l.exit[0]);assert(c>=0);
  int d=move_to(&g,&l,1,l.exit[1]);assert(d>=0&&g.won);
  printf("%02d %-18s solved in %d ticks\n",i+1,l.name,a+b+c+d);
 }
 const char *p="test-progress.dat";remove(p);assert(save_read(p)==0);
 for(int i=0;i<LEVEL_COUNT;i++){assert(save_write(p,i));assert(save_read(p)==i);}
 FILE*f=fopen(p,"wb");assert(f);fputs("corrupt",f);fclose(f);assert(save_read(p)==0);remove(p);
 Level l;Game g;level_load(1,&l);game_reset(&g,&l);g.b[0]=(Bot){7,10,0};game_step(&g,&l,0,0);game_step(&g,&l,0,0);assert(g.dead);
 puts("Campaign, death, save and corrupt-save tests passed.");return 0;
}
