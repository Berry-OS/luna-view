#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stdlib.h>
#include <string.h>
#define main luna_view_original_main
#include "../../luna-view.c"
#undef main
static const char *skin_light =
"body{color:#20242c;} .titlebar{background:rgba(245,247,251,.88);border-bottom:1px solid rgba(20,28,40,.12);}"
".image-title{color:#1f2937}.image-subtitle{color:rgba(31,41,55,.55)}.open-button,.top-icon{background:rgba(255,255,255,.74);color:#283447;border-color:rgba(20,28,40,.12)}"
".bottom-bar{background:rgba(247,249,252,.88);border-color:rgba(20,28,40,.12)}.control-button,.text-button,.zoom-label{color:#273244;background:rgba(255,255,255,.62);border-color:rgba(20,28,40,.10)}"
".image-info{color:rgba(31,41,55,.66)}";
static const char *skin_warm =
".titlebar{background:rgba(52,39,34,.84);border-bottom-color:rgba(255,224,190,.12)}.bottom-bar{background:rgba(46,34,31,.86);border-color:rgba(255,224,190,.11)}"
".open-button,.top-icon,.control-button,.text-button,.zoom-label{background:rgba(255,231,204,.10);border-color:rgba(255,226,194,.13);color:#fff2e4}.image-subtitle,.image-info{color:rgba(255,236,218,.58)}";
int main(int argc,char**argv){ const char*s=getenv("LUNA_VIEW_SCREENSHOT_SKIN"); if(s&&*s){ const char*extra=!strcmp(s,"light")?skin_light:skin_warm; size_t a=strlen(g_css),b=strlen(extra); char*merged=malloc(a+b+1); if(merged){memcpy(merged,g_css,a);memcpy(merged+a,extra,b+1);g_css=merged;} } return luna_view_original_main(argc,argv); }
