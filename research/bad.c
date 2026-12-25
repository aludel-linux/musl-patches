#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int c,char**v){char*volatile p=malloc(40);char*volatile q=malloc(40);setvbuf(stdout,0,_IONBF,0);
switch(v[1][0]){case'd':free(p);free(p);break; /* freed twice */
case'D':free(p);free(q);free(p);break; /* the same with another one between */
case'o':memset(p,65,64);free(p);free(q);for(int i=0;i<9;i++){char*volatile r=malloc(40);r[0]=1;}break; /* written past its end */
case'i':free(p+16);break; /* a pointer into the middle */
case'u':free(p);memset(p,65,16);{char*volatile a=malloc(40);char*volatile b=malloc(40);a[0]=b[0]=1;}break;} /* written after free */
puts("not noticed");}
