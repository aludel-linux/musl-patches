#include <dlfcn.h>
#include <stdio.h>
int main(int c,char**v){int r=0;for(int i=1;i<c;i++){void*p=dlopen(v[i],RTLD_NOW|RTLD_LOCAL);printf("%-42s %s\n",v[i],p?"ok":dlerror());fflush(stdout);r|=!p;}return r;}
