#define main game_main
#include "../../src/main.c"
#undef main
void audio_start(void){}void audio_mute(int v){(void)v;}void audio_fx(int v){(void)v;}void audio_stop(void){}
static void out(const char*path){FILE*f=fopen(path,"wb");fprintf(f,"P6\n480 272\n255\n");fwrite(pixels,1,sizeof pixels,f);fclose(f);}
int main(void){
 Progress p;progress_init(&p);p.unlocked=17;p.stars[0]=3;p.stars[1]=2;p.best[0]=81;
 draw_menu(&p,6,40,0);out("preview-output/menu.ppm");
 for(int i=0;i<3;i++){Game g;Level l;level_load(i*6+5,&l);game_reset(&g,&l);draw_game(&g,&l,i*6+5,24,g.b,0,0,0);char a[64];snprintf(a,sizeof a,"preview-output/zone%d.ppm",i);out(a);}
 tutorial(0,20);out("preview-output/manual.ppm");
 splash(30,0,&p);out("preview-output/splash.ppm");
 backdrop(2,0);center(36,"TWIN RELAY",6,pale);center(81,"THE STATION CUT",2,teal);
 robot(0,134,105,6,25,0,1);robot(1,256,105,6,25,0,-1);center(245,"18 RELAYS - TWO HEROES - ONE MISSION",1,pale);out("preview-output/pic1.ppm");
 rect(0,0,144,80,RGB(10,21,32));rect(0,0,144,2,teal);rect(0,78,144,2,amber);
 label(8,7,"TWIN RELAY",2,pale);robot(0,28,25,2,0,0,1);robot(1,84,25,2,0,0,-1);label(21,66,"STATION CUT",1,teal);
 FILE*f=fopen("preview-output/icon.ppm","wb");fprintf(f,"P6\n144 80\n255\n");for(int y=0;y<80;y++)fwrite(pixels[y],1,144*3,f);fclose(f);
 return 0;
}
