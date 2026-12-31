"""Convert an original source track to the handheld's simple IMA stream."""
import sys, subprocess, struct, array, math
from pathlib import Path
src,dst=sys.argv[1:3]
raw=subprocess.check_output(['ffmpeg','-v','error','-i',src,'-f','s16le','-ac','1','-ar','22050','-'])
a=array.array('h');a.frombytes(raw)
n=11025
# Crossfade the tail and head, then play from the end of the fade.
samples=list(a[n:-n])
samples += [round(a[len(a)-n+i]*(1-i/n)+a[i]*(i/n)) for i in range(n)]
peak=max(abs(x) for x in samples);gain=min(1.,26000/max(1,peak))
samples=[int(x*gain) for x in samples]
steps=[7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767]
changes=[-1,-1,-1,-1,2,4,6,8]
pred=0;idx=0;out=bytearray();low=0;err=0
for i,target in enumerate(samples):
 step=steps[idx];diff=target-pred;code=8 if diff<0 else 0;diff=abs(diff);delta=step>>3
 for bit,val in ((4,step),(2,step>>1),(1,step>>2)):
  if diff>=val:code|=bit;diff-=val;delta+=val
 pred=max(-32768,min(32767,pred+(-delta if code&8 else delta)))
 idx=max(0,min(88,idx+changes[code&7]))
 err+=(target-pred)**2
 if i%2:out.append(low|(code<<4))
 else:low=code
if len(samples)%2:out.append(low)
Path(dst).write_bytes(b'TRM1'+struct.pack('<I',len(samples))+out)
print(f'{len(samples)/22050:.2f}s, {len(out)+8} bytes; RMS codec error {math.sqrt(err/len(samples)):.1f}')
