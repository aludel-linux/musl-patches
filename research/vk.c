#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>
int main(void){void*h=dlopen("/usr/lib/libGLX_nvidia.so.0",RTLD_NOW);if(!h){puts(dlerror());return 1;}
PFN_vkVoidFunction (*g)(VkInstance,const char*)=(void*)dlsym(h,"vk_icdGetInstanceProcAddr");int(*neg)(unsigned*)=(void*)dlsym(h,"vk_icdNegotiateLoaderICDInterfaceVersion");unsigned v=5;if(neg)printf("negotiate %d v%u\n",neg(&v),v);
PFN_vkCreateInstance ci=(void*)g(0,"vkCreateInstance");VkApplicationInfo ai={.sType=0,.apiVersion=VK_API_VERSION_1_3};VkInstanceCreateInfo c={.sType=1,.pApplicationInfo=&ai};VkInstance i;int r=ci(&c,0,&i);printf("vkCreateInstance %d\n",r);if(r)return 1;
PFN_vkEnumeratePhysicalDevices e=(void*)g(i,"vkEnumeratePhysicalDevices");unsigned n=4;VkPhysicalDevice d[4];r=e(i,&n,d);printf("devices %u (%d)\n",n,r);if(r||!n)return 1;
VkPhysicalDeviceProperties p;((PFN_vkGetPhysicalDeviceProperties)g(i,"vkGetPhysicalDeviceProperties"))(d[0],&p);puts(p.deviceName);
float q=1;VkDeviceQueueCreateInfo qi={.sType=2,.queueCount=1,.pQueuePriorities=&q};VkDeviceCreateInfo di={.sType=3,.queueCreateInfoCount=1,.pQueueCreateInfos=&qi};VkDevice dev;r=((PFN_vkCreateDevice)g(i,"vkCreateDevice"))(d[0],&di,0,&dev);printf("vkCreateDevice %d\n",r);return r;}
