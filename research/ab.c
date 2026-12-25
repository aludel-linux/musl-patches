// threads allocate and free small blocks; "pass": a block is freed by another thread than the one that asked for it
#define _GNU_SOURCE
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/resource.h>
#define N 4096
static int ops,pass;static _Atomic(void*) box[N];
static void*run(void*a){unsigned s=(unsigned)(size_t)a*2654435761u+1;void**w=calloc(N,sizeof*w);
for(int i=0;i<ops;i++){s^=s<<13;s^=s>>17;s^=s<<5;unsigned k=s%N,z=16+(s>>12)%(s&256?1008:112);char*p=malloc(z);p[0]=p[z-1]=1;if(pass)free(atomic_exchange(&box[k],p));else{free(w[k]);w[k]=p;}}
for(int i=0;i<N;i++)free(w[i]);free(w);return 0;}
static double now(int c){struct timespec t;clock_gettime(c,&t);return t.tv_sec+t.tv_nsec/1e9;}
int main(int c,char**v){int n=atoi(v[1]);ops=atoi(v[2]);pass=atoi(v[3]);pthread_t t[64];double a=now(CLOCK_MONOTONIC),b=now(CLOCK_PROCESS_CPUTIME_ID);
for(long i=0;i<n;i++)pthread_create(t+i,0,run,(void*)(i+1));for(int i=0;i<n;i++)pthread_join(t[i],0);
struct rusage r;getrusage(RUSAGE_SELF,&r);printf("%.2f %.2f %ld\n",now(CLOCK_MONOTONIC)-a,now(CLOCK_PROCESS_CPUTIME_ID)-b,r.ru_maxrss);}
