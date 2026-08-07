#ifndef GLFW3_H
#define GLFW3_H
#include <stddef.h>

#include <stdint.h>
#include <stddef.h>
typedef unsigned int GLenum; typedef unsigned char GLboolean; typedef unsigned int GLbitfield; typedef void GLvoid; typedef signed char GLbyte; typedef short GLshort; typedef int GLint; typedef int GLsizei; typedef unsigned char GLubyte; typedef unsigned short GLushort; typedef unsigned int GLuint; typedef float GLfloat; typedef ptrdiff_t GLsizeiptr; typedef ptrdiff_t GLintptr; typedef char GLchar;
#define GL_FALSE 0
#define GL_ONE 1
#define GL_FLOAT 0x1406
#define GL_UNSIGNED_BYTE 0x1401
#define GL_TRIANGLES 0x0004
#define GL_TRIANGLE_FAN 0x0006
#define GL_DST_COLOR 0x0306
#define GL_SRC_ALPHA 0x0302
#define GL_ONE_MINUS_SRC_ALPHA 0x0303
#define GL_ONE_MINUS_DST_COLOR 0x0307
#define GL_TEXTURE_2D 0x0DE1
#define GL_RGBA 0x1908
#define GL_LINEAR 0x2601
#define GL_TEXTURE_MAG_FILTER 0x2800
#define GL_TEXTURE_MIN_FILTER 0x2801
#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_COLOR_BUFFER_BIT 0x00004000
#define GL_BLEND 0x0BE2
#define GL_SCISSOR_TEST 0x0C11
#define GL_ARRAY_BUFFER 0x8892
#define GL_STATIC_DRAW 0x88E4
#define GL_DYNAMIC_DRAW 0x88E8
#define GL_FRAGMENT_SHADER 0x8B30
#define GL_VERTEX_SHADER 0x8B31
#define GL_COMPILE_STATUS 0x8B81
#define GL_LINK_STATUS 0x8B82
#define GL_INFO_LOG_LENGTH 0x8B84
#define GL_TEXTURE0 0x84C0
#define GL_CLAMP_TO_EDGE 0x812F
#define GL_RED 0x1903
#define GL_FRAMEBUFFER 0x8D40
#define GL_DRAW_FRAMEBUFFER 0x8CA9
#define GL_READ_FRAMEBUFFER 0x8CA8
#define GL_COLOR_ATTACHMENT0 0x8CE0
#define GL_FRAMEBUFFER_COMPLETE 0x8CD5
#ifdef __cplusplus
extern "C" {
#endif
#define GLFW_VERSION_MAJOR 3
#define GLFW_VERSION_MINOR 3
#define GLFW_TRUE 1
#define GLFW_FALSE 0
#define GLFW_DONT_CARE -1
#define GLFW_RELEASE 0
#define GLFW_PRESS 1
#define GLFW_REPEAT 2
#define GLFW_MOUSE_BUTTON_LEFT 0
#define GLFW_MOD_SHIFT 0x0001
#define GLFW_MOD_CONTROL 0x0002
#define GLFW_MOD_ALT 0x0004
#define GLFW_MOD_SUPER 0x0008
#define GLFW_KEY_SPACE 32
#define GLFW_KEY_0 48
#define GLFW_KEY_1 49
#define GLFW_KEY_C 67
#define GLFW_KEY_A 65
#define GLFW_KEY_L 76
#define GLFW_KEY_V 86
#define GLFW_KEY_X 88
#define GLFW_KEY_COMMA 44
#define GLFW_KEY_F 70
#define GLFW_KEY_O 79
#define GLFW_KEY_R 82
#define GLFW_KEY_SLASH 47
#define GLFW_KEY_ESCAPE 256
#define GLFW_KEY_ENTER 257
#define GLFW_KEY_TAB 258
#define GLFW_KEY_BACKSPACE 259
#define GLFW_KEY_DELETE 261
#define GLFW_KEY_RIGHT 262
#define GLFW_KEY_LEFT 263
#define GLFW_KEY_DOWN 264
#define GLFW_KEY_UP 265
#define GLFW_KEY_PAGE_UP 266
#define GLFW_KEY_PAGE_DOWN 267
#define GLFW_KEY_HOME 268
#define GLFW_KEY_END 269
#define GLFW_KEY_F2 291
#define GLFW_KEY_F4 293
#define GLFW_KEY_F11 300
#define GLFW_KEY_KP_ENTER 335
#define GLFW_KEY_KP_SUBTRACT 333
#define GLFW_KEY_KP_ADD 334
#define GLFW_KEY_EQUAL 61
#define GLFW_KEY_MINUS 45
#define GLFW_CONTEXT_VERSION_MAJOR 0x00022002
#define GLFW_CONTEXT_VERSION_MINOR 0x00022003
#define GLFW_OPENGL_PROFILE 0x00022008
#define GLFW_OPENGL_CORE_PROFILE 0x00032001
#define GLFW_SAMPLES 0x0002100D
#define GLFW_DECORATED 0x00020005
#define GLFW_RESIZABLE 0x00020003
#define GLFW_VISIBLE 0x00020004
#define GLFW_TRANSPARENT_FRAMEBUFFER 0x0002000A
#define GLFW_SCALE_TO_MONITOR 0x0002200C
#define GLFW_DOUBLEBUFFER 0x00021010
#define GLFW_MAXIMIZED 0x00020008
#define GLFW_ARROW_CURSOR 0x00036001
#define GLFW_IBEAM_CURSOR 0x00036002
#define GLFW_CROSSHAIR_CURSOR 0x00036003
#define GLFW_HAND_CURSOR 0x00036004
#define GLFW_HRESIZE_CURSOR 0x00036005
#define GLFW_VRESIZE_CURSOR 0x00036006

typedef struct GLFWwindow GLFWwindow;
typedef struct GLFWcursor GLFWcursor;
typedef struct GLFWmonitor GLFWmonitor;
typedef void (*GLFWglproc)(void);
typedef struct GLFWvidmode { int width,height; int redBits,greenBits,blueBits; int refreshRate; } GLFWvidmode;
typedef void (*GLFWerrorfun)(int,const char*);
typedef void (*GLFWwindowsizefun)(GLFWwindow*,int,int);
typedef void (*GLFWframebuffersizefun)(GLFWwindow*,int,int);
typedef void (*GLFWcursorposfun)(GLFWwindow*,double,double);
typedef void (*GLFWmousebuttonfun)(GLFWwindow*,int,int,int);
typedef void (*GLFWscrollfun)(GLFWwindow*,double,double);
typedef void (*GLFWkeyfun)(GLFWwindow*,int,int,int,int);
typedef void (*GLFWcharfun)(GLFWwindow*,unsigned int);
typedef void (*GLFWdropfun)(GLFWwindow*,int,const char**);
typedef void (*GLFWwindowrefreshfun)(GLFWwindow*);
typedef void (*GLFWwindowcontentscalefun)(GLFWwindow*,float,float);

GLFWerrorfun glfwSetErrorCallback(GLFWerrorfun cb);
int glfwInit(void); void glfwTerminate(void); void glfwDefaultWindowHints(void); void glfwWindowHint(int,int);
GLFWwindow* glfwCreateWindow(int,int,const char*,GLFWmonitor*,GLFWwindow*); void glfwDestroyWindow(GLFWwindow*);
void glfwMakeContextCurrent(GLFWwindow*); void glfwSwapInterval(int); void glfwSwapBuffers(GLFWwindow*);
GLFWglproc glfwGetProcAddress(const char*); double glfwGetTime(void);
void glfwSetWindowSizeLimits(GLFWwindow*,int,int,int,int); void glfwGetWindowSize(GLFWwindow*,int*,int*); void glfwGetFramebufferSize(GLFWwindow*,int*,int*);
void glfwGetWindowPos(GLFWwindow*,int*,int*); void glfwSetWindowPos(GLFWwindow*,int,int); void glfwSetWindowSize(GLFWwindow*,int,int);
void glfwSetWindowTitle(GLFWwindow*,const char*); void glfwShowWindow(GLFWwindow*); void glfwIconifyWindow(GLFWwindow*); void glfwMaximizeWindow(GLFWwindow*); void glfwRestoreWindow(GLFWwindow*);
int glfwGetWindowAttrib(GLFWwindow*,int); void glfwSetWindowMonitor(GLFWwindow*,GLFWmonitor*,int,int,int,int,int);
GLFWmonitor* glfwGetPrimaryMonitor(void); const GLFWvidmode* glfwGetVideoMode(GLFWmonitor*);
void glfwSetWindowShouldClose(GLFWwindow*,int); int glfwWindowShouldClose(GLFWwindow*);
void glfwPollEvents(void); void glfwWaitEvents(void); void glfwWaitEventsTimeout(double); void glfwPostEmptyEvent(void);
void glfwGetCursorPos(GLFWwindow*,double*,double*); int glfwGetMouseButton(GLFWwindow*,int);
GLFWcursor* glfwCreateStandardCursor(int); void glfwDestroyCursor(GLFWcursor*); void glfwSetCursor(GLFWwindow*,GLFWcursor*);
void glfwSetClipboardString(GLFWwindow*,const char*); const char* glfwGetClipboardString(GLFWwindow*);
void glfwGetWindowContentScale(GLFWwindow*,float*,float*);
GLFWwindowsizefun glfwSetWindowSizeCallback(GLFWwindow*,GLFWwindowsizefun);
GLFWframebuffersizefun glfwSetFramebufferSizeCallback(GLFWwindow*,GLFWframebuffersizefun);
GLFWcursorposfun glfwSetCursorPosCallback(GLFWwindow*,GLFWcursorposfun);
GLFWmousebuttonfun glfwSetMouseButtonCallback(GLFWwindow*,GLFWmousebuttonfun);
GLFWscrollfun glfwSetScrollCallback(GLFWwindow*,GLFWscrollfun);
GLFWkeyfun glfwSetKeyCallback(GLFWwindow*,GLFWkeyfun);
GLFWcharfun glfwSetCharCallback(GLFWwindow*,GLFWcharfun);
GLFWdropfun glfwSetDropCallback(GLFWwindow*,GLFWdropfun);
GLFWwindowrefreshfun glfwSetWindowRefreshCallback(GLFWwindow*,GLFWwindowrefreshfun);
GLFWwindowcontentscalefun glfwSetWindowContentScaleCallback(GLFWwindow*,GLFWwindowcontentscalefun);
#ifdef __cplusplus
}
#endif
#endif
