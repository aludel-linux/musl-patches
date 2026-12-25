#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){void*volatile p[64];for(int i=0;i<64;i++){p[i]=malloc(16+i*24);memset(p[i],1,16+i*24);}
char b[256];FILE*f=fopen("/proc/self/status","r");while(fgets(b,256,f))if(!strncmp(b,"VmSize",6)||!strncmp(b,"VmRSS",5)||!strncmp(b,"RssAnon",7))fputs(b,stdout);}
