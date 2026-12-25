#define _GNU_SOURCE
#include <unistd.h>
/* only for this trial: the X11 libraries of the host are built for a new glibc, too */
#include <stdlib.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdarg.h>
long __isoc23_strtol(const char*a,char**b,int c){return strtol(a,b,c);}
unsigned long __isoc23_strtoul(const char*a,char**b,int c){return strtoul(a,b,c);}
long long __isoc23_strtoll(const char*a,char**b,int c){return strtoll(a,b,c);}
unsigned long long __isoc23_strtoull(const char*a,char**b,int c){return strtoull(a,b,c);}
int __isoc23_sscanf(const char*s,const char*f,...){va_list a;va_start(a,f);int r=vsscanf(s,f,a);va_end(a);return r;}
#include <sys/random.h>
#include <stdint.h>
void arc4random_buf(void*p,size_t n){char*c=p;while(n){size_t k=n>256?256:n;if(getentropy(c,k))abort();c+=k;n-=k;}}
uint32_t arc4random(void){uint32_t r;arc4random_buf(&r,4);return r;}
uint32_t arc4random_uniform(uint32_t n){return n?arc4random()%n:0;}
