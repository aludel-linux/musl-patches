#include <dlfcn.h>
#include <stdio.h>
typedef unsigned long long P;
#define F(n) int (*n)()=(int(*)())dlsym(h,#n)
#define T(x) do{int r=(x);printf("%-28.28s %d\n",#x,r);fflush(stdout);if(r)return 1;}while(0)
int main(void){void*h=dlopen("/usr/lib/libcuda.so.1",RTLD_NOW);if(!h){puts(dlerror());return 1;}
F(cuInit);F(cuDeviceGet);F(cuDeviceGetName);F(cuCtxCreate_v2);F(cuMemAlloc_v2);F(cuMemsetD32_v2);F(cuMemcpyDtoH_v2);F(cuModuleLoadData);F(cuModuleGetFunction);F(cuLaunchKernel);F(cuCtxSynchronize);F(cuCtxDestroy_v2);
int d;char n[99];void*c,*m,*f;P p;static unsigned b[1024];
T(cuInit(0));T(cuDeviceGet(&d,0));T(cuDeviceGetName(n,99,d));puts(n);T(cuCtxCreate_v2(&c,0,d));T(cuMemAlloc_v2(&p,4096L));T(cuMemsetD32_v2(p,7,1024L));
const char*x=".version 6.0\n.target sm_50\n.address_size 64\n.visible .entry sq(.param .u64 a){.reg .u64 r0,r1,r2;.reg .u32 i,v;ld.param.u64 r0,[a];cvta.to.global.u64 r0,r0;mov.u32 i,%tid.x;mul.wide.u32 r1,i,4;add.u64 r2,r0,r1;ld.global.u32 v,[r2];mad.lo.u32 v,i,i,v;st.global.u32 [r2],v;ret;}";
T(cuModuleLoadData(&m,x));T(cuModuleGetFunction(&f,m,"sq"));void*a[]={&p};T(cuLaunchKernel(f,1,1,1,1024,1,1,0,(void*)0,a,(void*)0));T(cuCtxSynchronize());T(cuMemcpyDtoH_v2(b,p,4096L));
int bad=0;for(unsigned i=0;i<1024;i++)bad+=b[i]!=i*i+7;printf("computed on the card, wrong values: %d of 1024\n",bad);T(cuCtxDestroy_v2(c));return !!bad;}
