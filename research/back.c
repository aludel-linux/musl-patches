// 200 MiB in small blocks, all freed: how much is still held at once, and one second later
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static int rss(void){char b[256];int r=0;FILE*f=fopen("/proc/self/status","r");while(fgets(b,256,f))if(!strncmp(b,"RssAnon",7))r=atoi(b+8)>>10;fclose(f);return r;}
int main(void){static void*p[400000];for(int i=0;i<400000;i++){size_t z=16+i%1000;p[i]=malloc(z);memset(p[i],1,z);}int a=rss();for(int i=0;i<400000;i++)free(p[i]);int b=rss();sleep(1);for(int i=0;i<1000;i++){void*volatile q=malloc(i+1);free(q);}printf("full %d, freed %d, after 1 s %d MiB\n",a,b,rss());}
