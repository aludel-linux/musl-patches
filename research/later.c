// frees 200 MiB, then goes on with a little work (about 1 MiB of mixed blocks every 100 ms), like a desktop program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static int rss(void){char b[256];int r=0;FILE*f=fopen("/proc/self/status","r");while(fgets(b,256,f))if(!strncmp(b,"RssAnon",7))r=atoi(b+8)>>10;fclose(f);return r;}
static void*p[400000],*q[600];
int main(void){for(int i=0;i<400000;i++){size_t z=16+i%1000;p[i]=malloc(z);memset(p[i],1,z);}for(int i=0;i<400000;i++)free(p[i]);printf("at once %d",rss());
for(int r=1;r<=30;r++){usleep(100000);for(int i=0;i<600;i++){size_t z=i%50?64+i*3:16384;q[i]=malloc(z);memset(q[i],1,z);}for(int i=0;i<600;i++)free(q[i]);if(r==1||r==10||r==30)printf(", %.1f s %d",r/10.,rss());}puts(" MiB");}
