#include <pspkernel.h>
#include <pspaudio.h>
#include <stdint.h>
#include <stdlib.h>
#include "audio.h"
#include "music.h"
static int chan=-1,tid=-1;
static volatile int active=0,muted=0,event=-1;
static int16_t*music;static size_t count;
static short __attribute__((aligned(64))) buffers[2][1024];
static int worker(SceSize args,void*arg){
 (void)args;(void)arg;
 size_t pos=0;int half=0,remaining=0,duration=1,kind=0,buffer=0;
 unsigned phase=0,noise=0x9e3779b9u;
 while(active){
  int new_event=event;if(new_event>=0){event=-1;kind=new_event;duration=kind==3?9000:kind==2?7000:kind==1?4500:2200;remaining=duration;phase=0;}
  for(int i=0;i<1024;i++){
   int v=0;
   if(music&&count){
    int a=music[pos];int b=music[(pos+1)%count];v=(half?(a+b)/2:a)/3;
    if(half)pos=(pos+1)%count;
    half^=1;
   }
   if(remaining>0){
    unsigned hz=(kind==0?380:kind==1?800:kind==2?660:180)+(unsigned)(kind==3?remaining:duration-remaining)/16;
    phase+=hz*65536u/44100u;
    int tri=(int)(phase&65535u);tri=tri<32768?tri-16384:49152-tri;
    int amp=remaining*6/duration;
    if(kind==3){noise^=noise<<13;noise^=noise>>17;noise^=noise<<5;tri=(tri+(int)(noise&8191)-4096)/2;}
    v+=tri*amp/25;remaining--;
   }
   if(v>32767)v=32767;if(v<-32768)v=-32768;
   buffers[buffer][i]=muted?0:(short)v;
  }
  sceAudioOutputBlocking(chan,0x6000,buffers[buffer]);buffer^=1;
 }
 return 0;
}
void audio_start(void){
 music=music_load("relay.trm",&count);
 if(!music)music=music_load("assets/relay.trm",&count);
 chan=sceAudioChReserve(PSP_AUDIO_NEXT_CHANNEL,1024,PSP_AUDIO_FORMAT_MONO);if(chan<0)return;
 tid=sceKernelCreateThread("RelayAudio",worker,0x18,0x6000,0,0);
 if(tid<0){sceAudioChRelease(chan);chan=-1;return;}
 active=1;if(sceKernelStartThread(tid,0,0)<0){active=0;sceKernelDeleteThread(tid);tid=-1;sceAudioChRelease(chan);chan=-1;}
}
void audio_mute(int mute){muted=mute;}
void audio_fx(int type){event=type;}
void audio_stop(void){
 active=0;
 if(tid>=0){sceKernelWaitThreadEnd(tid,0);sceKernelDeleteThread(tid);tid=-1;}
 if(chan>=0){sceAudioChRelease(chan);chan=-1;}free(music);music=NULL;
}
