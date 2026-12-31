#include "../src/music.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
int main(void){
 size_t n;int16_t *p=music_load("assets/relay.trm",&n);assert(p&&n>30*22050&&n<33*22050);
 int peak=0;for(size_t i=0;i<n;i++){int v=abs(p[i]);if(v>peak)peak=v;}assert(peak>1000&&peak<32768);
 printf("Original soundtrack decoded: %zu samples, peak %d\n",n,peak);free(p);
 assert(!music_load("missing.trm",&n)&&n==0);return 0;
}
