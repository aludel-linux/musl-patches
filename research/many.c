// what a desktop program keeps: 200000 small blocks of mixed size, every second one freed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){static char*p[200000];unsigned s=7;size_t w=0;for(int i=0;i<200000;i++){s=s*1103515245+12345;size_t z=16+(s>>16)%600;p[i]=malloc(z);memset(p[i],1,z);w+=i&1?z:0;}for(int i=0;i<200000;i+=2)free(p[i]);
char b[256];FILE*f=fopen("/proc/self/status","r");while(fgets(b,256,f))if(!strncmp(b,"RssAnon",7))printf("kept %zu MiB, uses %d MiB\n",w>>20,atoi(b+8)>>10);}
