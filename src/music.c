#include "music.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const int steps[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
static const int change[8]={-1,-1,-1,-1,2,4,6,8};
int16_t*music_load(const char*path,size_t*count){
 *count=0;FILE*f=fopen(path,"rb");if(!f)return NULL;
 unsigned char h[8];if(fread(h,1,8,f)!=8||memcmp(h,"TRM1",4)){fclose(f);return NULL;}
 uint32_t n=(uint32_t)h[4]|(uint32_t)h[5]<<8|(uint32_t)h[6]<<16|(uint32_t)h[7]<<24;
 if(n<100||n>22050*90){fclose(f);return NULL;}
 int16_t*a=malloc((size_t)n*sizeof *a);if(!a){fclose(f);return NULL;}
 int pred=0,index=0,b=0;
 for(uint32_t i=0;i<n;i++){
  if(!(i&1)){b=fgetc(f);if(b==EOF){free(a);fclose(f);return NULL;}}
  int c=(i&1)?b>>4:b&15,step=steps[index],d=step>>3;
  if(c&4)d+=step;
  if(c&2)d+=step>>1;
  if(c&1)d+=step>>2;
  pred+=(c&8)?-d:d;pred=pred<-32768?-32768:pred>32767?32767:pred;
  index+=change[c&7];index=index<0?0:index>88?88:index;
  a[i]=(int16_t)pred;
 }
 if(fgetc(f)!=EOF){free(a);fclose(f);return NULL;}
 fclose(f);*count=n;return a;
}
