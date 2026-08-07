#define _GNU_SOURCE
#include "GLFW/glfw3.h"
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef struct SDL_Window SDL_Window; typedef void* SDL_GLContext;
static void *sdl;
#define SDL_INIT_VIDEO 0x20u
#define SDL_WINDOWPOS_UNDEFINED_MASK 0x1FFF0000u
#define SDL_WINDOW_OPENGL 0x00000002u
#define SDL_WINDOW_HIDDEN 0x00000008u
#define SDL_WINDOW_BORDERLESS 0x00000010u
#define SDL_WINDOW_RESIZABLE 0x00000020u
#define SDL_WINDOW_MAXIMIZED 0x00000080u
#define SDL_WINDOW_ALLOW_HIGHDPI 0x00002000u
#define SDL_GL_DOUBLEBUFFER 5
#define SDL_GL_MULTISAMPLEBUFFERS 13
#define SDL_GL_MULTISAMPLESAMPLES 14
#define SDL_GL_CONTEXT_MAJOR_VERSION 17
#define SDL_GL_CONTEXT_MINOR_VERSION 18
#define SDL_GL_CONTEXT_PROFILE_MASK 21
#define SDL_GL_CONTEXT_PROFILE_CORE 1
#define SDL_WINDOW_FULLSCREEN_DESKTOP 0x00001001u
static int (*pSDL_Init)(unsigned); static void (*pSDL_Quit)(void); static int (*pSDL_GL_SetAttribute)(int,int);
static SDL_Window* (*pSDL_CreateWindow)(const char*,int,int,int,int,unsigned); static void (*pSDL_DestroyWindow)(SDL_Window*);
static SDL_GLContext (*pSDL_GL_CreateContext)(SDL_Window*); static void (*pSDL_GL_DeleteContext)(SDL_GLContext); static int (*pSDL_GL_MakeCurrent)(SDL_Window*,SDL_GLContext);
static void* (*pSDL_GL_GetProcAddress)(const char*); static int (*pSDL_GL_SetSwapInterval)(int); static void (*pSDL_GL_SwapWindow)(SDL_Window*);
static void (*pSDL_GetWindowSize)(SDL_Window*,int*,int*); static void (*pSDL_GL_GetDrawableSize)(SDL_Window*,int*,int*); static void (*pSDL_GetWindowPosition)(SDL_Window*,int*,int*);
static void (*pSDL_SetWindowPosition)(SDL_Window*,int,int); static void (*pSDL_SetWindowSize)(SDL_Window*,int,int); static void (*pSDL_SetWindowTitle)(SDL_Window*,const char*);
static void (*pSDL_ShowWindow)(SDL_Window*); static void (*pSDL_HideWindow)(SDL_Window*); static void (*pSDL_MaximizeWindow)(SDL_Window*); static void (*pSDL_RestoreWindow)(SDL_Window*);
static unsigned (*pSDL_GetWindowFlags)(SDL_Window*); static int (*pSDL_SetWindowFullscreen)(SDL_Window*,unsigned);
static int (*pSDL_SetClipboardText)(const char*); static char* (*pSDL_GetClipboardText)(void); static void (*pSDL_free)(void*);
static const char* (*pSDL_GetError)(void);
#define LOAD(name) do { *(void**)(&p##name)=dlsym(sdl,#name); if(!p##name){fprintf(stderr,"missing %s\n",#name); return 0;} } while(0)
static int load_sdl(void){ if(sdl) return 1; sdl=dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_LOCAL); if(!sdl) return 0;
LOAD(SDL_Init); LOAD(SDL_Quit); LOAD(SDL_GL_SetAttribute); LOAD(SDL_CreateWindow); LOAD(SDL_DestroyWindow); LOAD(SDL_GL_CreateContext); LOAD(SDL_GL_DeleteContext); LOAD(SDL_GL_MakeCurrent); LOAD(SDL_GL_GetProcAddress); LOAD(SDL_GL_SetSwapInterval); LOAD(SDL_GL_SwapWindow); LOAD(SDL_GetWindowSize); LOAD(SDL_GL_GetDrawableSize); LOAD(SDL_GetWindowPosition); LOAD(SDL_SetWindowPosition); LOAD(SDL_SetWindowSize); LOAD(SDL_SetWindowTitle); LOAD(SDL_ShowWindow); LOAD(SDL_HideWindow); LOAD(SDL_MaximizeWindow); LOAD(SDL_RestoreWindow); LOAD(SDL_GetWindowFlags); LOAD(SDL_SetWindowFullscreen); LOAD(SDL_SetClipboardText); LOAD(SDL_GetClipboardText); LOAD(SDL_free); LOAD(SDL_GetError); return 1; }
struct GLFWwindow { SDL_Window *w; SDL_GLContext ctx; int should_close; int swaps; int width,height; double cursor_x,cursor_y; GLFWwindowsizefun wsz; GLFWframebuffersizefun fsz; GLFWcursorposfun cpos; GLFWmousebuttonfun mb; GLFWscrollfun scr; GLFWkeyfun key; GLFWcharfun chr; GLFWdropfun drop; GLFWwindowrefreshfun refresh; GLFWwindowcontentscalefun scale; };
struct GLFWcursor { int dummy; }; struct GLFWmonitor { int dummy; };
static GLFWerrorfun errcb; static int hint_major=3,hint_minor=3,hint_samples=0,hint_decorated=1,hint_resizable=1,hint_visible=1; static GLFWwindow *current; static char *clipboard;
GLFWerrorfun glfwSetErrorCallback(GLFWerrorfun cb){GLFWerrorfun o=errcb;errcb=cb;return o;}
int glfwInit(void){ if(!load_sdl()) return 0; if(pSDL_Init(SDL_INIT_VIDEO)!=0){if(errcb)errcb(1,pSDL_GetError()); return 0;} return 1; }
void glfwTerminate(void){ if(pSDL_Quit)pSDL_Quit(); }
void glfwDefaultWindowHints(void){hint_major=3;hint_minor=3;hint_samples=0;hint_decorated=1;hint_resizable=1;hint_visible=1;}
void glfwWindowHint(int h,int v){ if(h==GLFW_CONTEXT_VERSION_MAJOR)hint_major=v; else if(h==GLFW_CONTEXT_VERSION_MINOR)hint_minor=v; else if(h==GLFW_SAMPLES)hint_samples=v; else if(h==GLFW_DECORATED)hint_decorated=v; else if(h==GLFW_RESIZABLE)hint_resizable=v; else if(h==GLFW_VISIBLE)hint_visible=v; }
GLFWwindow* glfwCreateWindow(int w,int h,const char*t,GLFWmonitor*m,GLFWwindow*s){(void)m;(void)s; pSDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,hint_major);pSDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,hint_minor);pSDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);pSDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1); unsigned f=SDL_WINDOW_OPENGL|SDL_WINDOW_ALLOW_HIGHDPI|(hint_visible?0:SDL_WINDOW_HIDDEN)|(hint_resizable?SDL_WINDOW_RESIZABLE:0)|(hint_decorated?0:SDL_WINDOW_BORDERLESS); SDL_Window* sw=pSDL_CreateWindow(t,SDL_WINDOWPOS_UNDEFINED_MASK,SDL_WINDOWPOS_UNDEFINED_MASK,w,h,f); if(!sw){if(errcb)errcb(2,pSDL_GetError());return NULL;} GLFWwindow*g=calloc(1,sizeof(*g));g->w=sw;g->width=w;g->height=h;g->ctx=pSDL_GL_CreateContext(sw); if(!g->ctx){if(errcb)errcb(3,pSDL_GetError());pSDL_DestroyWindow(sw);free(g);return NULL;} pSDL_GL_MakeCurrent(sw,g->ctx);return g;}
void glfwDestroyWindow(GLFWwindow*g){if(!g)return;if(g->ctx)pSDL_GL_DeleteContext(g->ctx);if(g->w)pSDL_DestroyWindow(g->w);free(g);} void glfwMakeContextCurrent(GLFWwindow*g){current=g;if(g)pSDL_GL_MakeCurrent(g->w,g->ctx);} void glfwSwapInterval(int i){pSDL_GL_SetSwapInterval(i);} GLFWglproc glfwGetProcAddress(const char*n){return (GLFWglproc)pSDL_GL_GetProcAddress(n);} double glfwGetTime(void){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);return ts.tv_sec+ts.tv_nsec/1e9;}
static void capture(GLFWwindow*g){const char*path=getenv("GLFW_CAPTURE_PATH"); if(!path||!*path)return; int w=0,h=0;pSDL_GL_GetDrawableSize(g->w,&w,&h); if(w<1||h<1)return; typedef void(*ReadPixels)(int,int,int,int,unsigned,unsigned,void*); ReadPixels rp=(ReadPixels)pSDL_GL_GetProcAddress("glReadPixels"); if(!rp)return; unsigned char*buf=malloc((size_t)w*h*4); if(!buf)return; rp(0,0,w,h,0x1908,0x1401,buf); FILE*f=fopen(path,"wb"); if(f){fprintf(f,"P6\n%d %d\n255\n",w,h); for(int y=h-1;y>=0;y--) for(int x=0;x<w;x++){unsigned char*p=buf+((size_t)y*w+x)*4; fwrite(p,1,3,f);} fclose(f);} free(buf);}
void glfwSwapBuffers(GLFWwindow*g){capture(g);pSDL_GL_SwapWindow(g->w);g->swaps++;int lim=3;const char*s=getenv("GLFW_CAPTURE_FRAMES");if(s&&atoi(s)>0)lim=atoi(s);if(g->swaps>=lim)g->should_close=1;}
void glfwSetWindowSizeLimits(GLFWwindow*g,int a,int b,int c,int d){(void)g;(void)a;(void)b;(void)c;(void)d;} void glfwGetWindowSize(GLFWwindow*g,int*w,int*h){pSDL_GetWindowSize(g->w,w,h);} void glfwGetFramebufferSize(GLFWwindow*g,int*w,int*h){pSDL_GL_GetDrawableSize(g->w,w,h);} void glfwGetWindowPos(GLFWwindow*g,int*x,int*y){pSDL_GetWindowPosition(g->w,x,y);} void glfwSetWindowPos(GLFWwindow*g,int x,int y){pSDL_SetWindowPosition(g->w,x,y);} void glfwSetWindowSize(GLFWwindow*g,int w,int h){pSDL_SetWindowSize(g->w,w,h);g->width=w;g->height=h;if(g->wsz)g->wsz(g,w,h);if(g->fsz){int fw,fh;pSDL_GL_GetDrawableSize(g->w,&fw,&fh);g->fsz(g,fw,fh);}}
void glfwSetWindowTitle(GLFWwindow*g,const char*t){pSDL_SetWindowTitle(g->w,t);} void glfwShowWindow(GLFWwindow*g){pSDL_ShowWindow(g->w);} void glfwIconifyWindow(GLFWwindow*g){pSDL_HideWindow(g->w);} void glfwMaximizeWindow(GLFWwindow*g){pSDL_MaximizeWindow(g->w);} void glfwRestoreWindow(GLFWwindow*g){pSDL_RestoreWindow(g->w);} int glfwGetWindowAttrib(GLFWwindow*g,int a){if(a==GLFW_MAXIMIZED)return !!(pSDL_GetWindowFlags(g->w)&SDL_WINDOW_MAXIMIZED);return 0;}
void glfwSetWindowMonitor(GLFWwindow*g,GLFWmonitor*m,int x,int y,int w,int h,int r){(void)r;if(m)pSDL_SetWindowFullscreen(g->w,SDL_WINDOW_FULLSCREEN_DESKTOP);else{pSDL_SetWindowFullscreen(g->w,0);pSDL_SetWindowPosition(g->w,x,y);pSDL_SetWindowSize(g->w,w,h);}} static GLFWmonitor mon; static GLFWvidmode mode={1920,1080,8,8,8,60}; GLFWmonitor*glfwGetPrimaryMonitor(void){return &mon;} const GLFWvidmode*glfwGetVideoMode(GLFWmonitor*m){(void)m;return &mode;}
void glfwSetWindowShouldClose(GLFWwindow*g,int v){g->should_close=v;} int glfwWindowShouldClose(GLFWwindow*g){return g->should_close;} void glfwPollEvents(void){} void glfwWaitEvents(void){usleep(16000);} void glfwWaitEventsTimeout(double s){if(s>0)usleep((useconds_t)(s*1000000));} void glfwPostEmptyEvent(void){}
void glfwGetCursorPos(GLFWwindow*g,double*x,double*y){if(x)*x=g->cursor_x;if(y)*y=g->cursor_y;} int glfwGetMouseButton(GLFWwindow*g,int b){(void)g;(void)b;return GLFW_RELEASE;} GLFWcursor*glfwCreateStandardCursor(int s){(void)s;return calloc(1,sizeof(GLFWcursor));} void glfwDestroyCursor(GLFWcursor*c){free(c);} void glfwSetCursor(GLFWwindow*g,GLFWcursor*c){(void)g;(void)c;}
void glfwSetClipboardString(GLFWwindow*g,const char*s){(void)g;free(clipboard);clipboard=strdup(s?s:"");if(pSDL_SetClipboardText)pSDL_SetClipboardText(s?s:"");} const char*glfwGetClipboardString(GLFWwindow*g){(void)g;return clipboard?clipboard:"";} void glfwGetWindowContentScale(GLFWwindow*g,float*x,float*y){(void)g;if(x)*x=1.0f;if(y)*y=1.0f;}
#define CBSET(fn,field,type) type fn(GLFWwindow*g,type cb){type o=g->field;g->field=cb;return o;}
CBSET(glfwSetWindowSizeCallback,wsz,GLFWwindowsizefun) CBSET(glfwSetFramebufferSizeCallback,fsz,GLFWframebuffersizefun) CBSET(glfwSetCursorPosCallback,cpos,GLFWcursorposfun) CBSET(glfwSetMouseButtonCallback,mb,GLFWmousebuttonfun) CBSET(glfwSetScrollCallback,scr,GLFWscrollfun) CBSET(glfwSetKeyCallback,key,GLFWkeyfun) CBSET(glfwSetCharCallback,chr,GLFWcharfun) CBSET(glfwSetDropCallback,drop,GLFWdropfun) CBSET(glfwSetWindowRefreshCallback,refresh,GLFWwindowrefreshfun) CBSET(glfwSetWindowContentScaleCallback,scale,GLFWwindowcontentscalefun)
