// worst case for giving back at once: every thread fills 16 MiB with small blocks and frees all of it, again and again
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>
#define N 32768
static int rounds;static void*run(void*a){void**p=malloc(N*sizeof*p);for(int r=0;r<rounds;r++){for(int i=0;i<N;i++){size_t z=16+(i*37)%1000;p[i]=malloc(z);memset(p[i],1,z);}for(int i=0;i<N;i++)free(p[i]);}free(p);return 0;}
static double now(int c){struct timespec t;clock_gettime(c,&t);return t.tv_sec+t.tv_nsec/1e9;}
int main(int c,char**v){int n=atoi(v[1]);rounds=atoi(v[2]);pthread_t t[64];double a=now(CLOCK_MONOTONIC),b=now(CLOCK_PROCESS_CPUTIME_ID);for(int i=0;i<n;i++)pthread_create(t+i,0,run,0);for(int i=0;i<n;i++)pthread_join(t[i],0);
struct rusage r;getrusage(RUSAGE_SELF,&r);printf("%.2f %.2f %ld\n",now(CLOCK_MONOTONIC)-a,now(CLOCK_PROCESS_CPUTIME_ID)-b,r.ru_maxrss);}
