#include <stdio.h>
#include <stdlib.h>
int main(int c,char**v){char*volatile p=malloc(40);char*volatile q=malloc(40);if(v[1][0]=='i')free(p+16);else{free(p);if(v[1][0]=='D')free(q);free(p);}
void*a[2000];for(int i=0;i<2000;i++)a[i]=malloc(40);
for(int i=0;i<2000;i++)for(int j=0;j<i;j++){long d=(char*)a[i]-(char*)a[j];if(d<0)d=-d;if(d<40){puts("SAME MEMORY TWICE");return 0;}}puts("harmless");}
