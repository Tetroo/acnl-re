#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <GL/gl.h>
#include <cstdint>
#include <cstddef>
#include <cstdio>

#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER                   0x8892
#define GL_ELEMENT_ARRAY_BUFFER           0x8893
#define GL_STATIC_DRAW                    0x88E4
#define GL_FRAGMENT_SHADER                0x8B30
#define GL_VERTEX_SHADER                  0x8B31
#define GL_COMPILE_STATUS                 0x8B81
#define GL_LINK_STATUS                    0x8B82
#define GL_TEXTURE0                       0x84C0
#define GL_CLAMP_TO_EDGE                  0x812F
#define GL_MIRRORED_REPEAT                0x8370
#define GL_FRAMEBUFFER                    0x8D40
#define GL_COLOR_ATTACHMENT0              0x8CE0
#define GL_DEPTH_ATTACHMENT               0x8D00
#define GL_RENDERBUFFER                   0x8D41
#define GL_DEPTH_COMPONENT24              0x81A6
#define GL_FRAMEBUFFER_COMPLETE           0x8CD5
#define WGL_CONTEXT_MAJOR_VERSION_ARB     0x2091
#define WGL_CONTEXT_MINOR_VERSION_ARB     0x2092
#define WGL_CONTEXT_PROFILE_MASK_ARB      0x9126
#define WGL_CONTEXT_CORE_PROFILE_BIT_ARB  0x00000001
#endif

typedef char GLchar;
typedef ptrdiff_t GLsizeiptr;

namespace acnl::hle::pica200 {

class GlHost {
public:
    using PFNGLGENBUFFERSPROC = void (APIENTRY*)(GLsizei, GLuint*);
    using PFNGLBINDBUFFERPROC = void (APIENTRY*)(GLenum, GLuint);
    using PFNGLBUFFERDATAPROC = void (APIENTRY*)(GLenum, GLsizeiptr, const void*, GLenum);
    using PFNGLGENVERTEXARRAYSPROC = void (APIENTRY*)(GLsizei, GLuint*);
    using PFNGLBINDVERTEXARRAYPROC = void (APIENTRY*)(GLuint);
    using PFNGLENABLEVERTEXATTRIBARRAYPROC = void (APIENTRY*)(GLuint);
    using PFNGLVERTEXATTRIBPOINTERPROC = void (APIENTRY*)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
    using PFNGLCREATESHADERPROC = GLuint (APIENTRY*)(GLenum);
    using PFNGLSHADERSOURCEPROC = void (APIENTRY*)(GLuint, GLsizei, const GLchar* const*, const GLint*);
    using PFNGLCOMPILESHADERPROC = void (APIENTRY*)(GLuint);
    using PFNGLGETSHADERIVPROC = void (APIENTRY*)(GLuint, GLenum, GLint*);
    using PFNGLGETSHADERINFOLOGPROC = void (APIENTRY*)(GLuint, GLsizei, GLsizei*, GLchar*);
    using PFNGLCREATEPROGRAMPROC = GLuint (APIENTRY*)();
    using PFNGLATTACHSHADERPROC = void (APIENTRY*)(GLuint, GLuint);
    using PFNGLLINKPROGRAMPROC = void (APIENTRY*)(GLuint);
    using PFNGLGETPROGRAMIVPROC = void (APIENTRY*)(GLuint, GLenum, GLint*);
    using PFNGLGETPROGRAMINFOLOGPROC = void (APIENTRY*)(GLuint, GLsizei, GLsizei*, GLchar*);
    using PFNGLUSEPROGRAMPROC = void (APIENTRY*)(GLuint);
    using PFNGLGETUNIFORMLOCATIONPROC = GLint (APIENTRY*)(GLuint, const GLchar*);
    using PFNGLUNIFORM1IPROC = void (APIENTRY*)(GLint, GLint);
    using PFNGLUNIFORM1FPROC = void (APIENTRY*)(GLint, GLfloat);
    using PFNGLUNIFORM3FPROC = void (APIENTRY*)(GLint, GLfloat, GLfloat, GLfloat);
    using PFNGLUNIFORM4FPROC = void (APIENTRY*)(GLint, GLfloat, GLfloat, GLfloat, GLfloat);
    using PFNGLUNIFORM2IPROC = void (APIENTRY*)(GLint, GLint, GLint);
    using PFNGLUNIFORM4IPROC = void (APIENTRY*)(GLint, GLint, GLint, GLint, GLint);
    using PFNGLUNIFORMMATRIX3FVPROC = void (APIENTRY*)(GLint, GLsizei, GLboolean, const GLfloat*);
    using PFNGLUNIFORMMATRIX4FVPROC = void (APIENTRY*)(GLint, GLsizei, GLboolean, const GLfloat*);
    using PFNGLACTIVETEXTUREPROC = void (APIENTRY*)(GLenum);
    using PFNGLGENFRAMEBUFFERSPROC = void (APIENTRY*)(GLsizei, GLuint*);
    using PFNGLBINDFRAMEBUFFERPROC = void (APIENTRY*)(GLenum, GLuint);
    using PFNGLFRAMEBUFFERTEXTURE2DPROC = void (APIENTRY*)(GLenum, GLenum, GLenum, GLuint, GLint);
    using PFNGLGENRENDERBUFFERSPROC = void (APIENTRY*)(GLsizei, GLuint*);
    using PFNGLBINDRENDERBUFFERPROC = void (APIENTRY*)(GLenum, GLuint);
    using PFNGLRENDERBUFFERSTORAGEPROC = void (APIENTRY*)(GLenum, GLenum, GLsizei, GLsizei);
    using PFNGLFRAMEBUFFERRENDERBUFFERPROC = void (APIENTRY*)(GLenum, GLenum, GLenum, GLuint);
    using PFNGLCHECKFRAMEBUFFERSTATUSPROC = GLenum (APIENTRY*)(GLenum);
    using PFNWGLCREATECONTEXTATTRIBSARBPROC = HGLRC (WINAPI*)(HDC, HGLRC, const int*);

    PFNGLGENBUFFERSPROC glGenBuffers = nullptr;
    PFNGLBINDBUFFERPROC glBindBuffer = nullptr;
    PFNGLBUFFERDATAPROC glBufferData = nullptr;
    PFNGLGENVERTEXARRAYSPROC glGenVertexArrays = nullptr;
    PFNGLBINDVERTEXARRAYPROC glBindVertexArray = nullptr;
    PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray = nullptr;
    PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer = nullptr;
    PFNGLCREATESHADERPROC glCreateShader = nullptr;
    PFNGLSHADERSOURCEPROC glShaderSource = nullptr;
    PFNGLCOMPILESHADERPROC glCompileShader = nullptr;
    PFNGLGETSHADERIVPROC glGetShaderiv = nullptr;
    PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog = nullptr;
    PFNGLCREATEPROGRAMPROC glCreateProgram = nullptr;
    PFNGLATTACHSHADERPROC glAttachShader = nullptr;
    PFNGLLINKPROGRAMPROC glLinkProgram = nullptr;
    PFNGLGETPROGRAMIVPROC glGetProgramiv = nullptr;
    PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog = nullptr;
    PFNGLUSEPROGRAMPROC glUseProgram = nullptr;
    PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation = nullptr;
    PFNGLUNIFORM1IPROC glUniform1i = nullptr;
    PFNGLUNIFORM1FPROC glUniform1f = nullptr;
    PFNGLUNIFORM3FPROC glUniform3f = nullptr;
    PFNGLUNIFORM4FPROC glUniform4f = nullptr;
    PFNGLUNIFORM2IPROC glUniform2i = nullptr;
    PFNGLUNIFORM4IPROC glUniform4i = nullptr;
    PFNGLUNIFORMMATRIX3FVPROC glUniformMatrix3fv = nullptr;
    PFNGLUNIFORMMATRIX4FVPROC glUniformMatrix4fv = nullptr;
    PFNGLACTIVETEXTUREPROC glActiveTexture = nullptr;
    PFNGLGENFRAMEBUFFERSPROC glGenFramebuffers = nullptr;
    PFNGLBINDFRAMEBUFFERPROC glBindFramebuffer = nullptr;
    PFNGLFRAMEBUFFERTEXTURE2DPROC glFramebufferTexture2D = nullptr;
    PFNGLGENRENDERBUFFERSPROC glGenRenderbuffers = nullptr;
    PFNGLBINDRENDERBUFFERPROC glBindRenderbuffer = nullptr;
    PFNGLRENDERBUFFERSTORAGEPROC glRenderbufferStorage = nullptr;
    PFNGLFRAMEBUFFERRENDERBUFFERPROC glFramebufferRenderbuffer = nullptr;
    PFNGLCHECKFRAMEBUFFERSTATUSPROC glCheckFramebufferStatus = nullptr;

    HWND hwnd = nullptr;
    HDC hdc = nullptr;
    HGLRC hglrc = nullptr;

    bool initHidden() {
        WNDCLASSA wc = {};
        wc.lpfnWndProc = DefWindowProcA;
        wc.hInstance = GetModuleHandleA(nullptr);
        wc.lpszClassName = "AcnlOffscreenGL";
        RegisterClassA(&wc);

        hwnd = CreateWindowA("AcnlOffscreenGL", "", WS_OVERLAPPEDWINDOW, 0, 0, 64, 64, nullptr, nullptr, wc.hInstance, nullptr);
        if (!hwnd) return false;
        hdc = GetDC(hwnd);

        PIXELFORMATDESCRIPTOR pfd = {};
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cDepthBits = 24;
        int pf = ChoosePixelFormat(hdc, &pfd);
        SetPixelFormat(hdc, pf, &pfd);

        HGLRC temp = wglCreateContext(hdc);
        wglMakeCurrent(hdc, temp);

        auto wglCreateContextAttribsARB = (PFNWGLCREATECONTEXTATTRIBSARBPROC)wglGetProcAddress("wglCreateContextAttribsARB");
        if (wglCreateContextAttribsARB) {
            int attribs[] = {
                WGL_CONTEXT_MAJOR_VERSION_ARB, 3,
                WGL_CONTEXT_MINOR_VERSION_ARB, 3,
                WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
                0
            };
            hglrc = wglCreateContextAttribsARB(hdc, nullptr, attribs);
            wglMakeCurrent(nullptr, nullptr);
            wglDeleteContext(temp);
            wglMakeCurrent(hdc, hglrc);
        } else {
            hglrc = temp;
        }

        auto load = [](const char* name) { return reinterpret_cast<void*>(wglGetProcAddress(name)); };
        glGenBuffers = (PFNGLGENBUFFERSPROC)load("glGenBuffers");
        glBindBuffer = (PFNGLBINDBUFFERPROC)load("glBindBuffer");
        glBufferData = (PFNGLBUFFERDATAPROC)load("glBufferData");
        glGenVertexArrays = (PFNGLGENVERTEXARRAYSPROC)load("glGenVertexArrays");
        glBindVertexArray = (PFNGLBINDVERTEXARRAYPROC)load("glBindVertexArray");
        glEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)load("glEnableVertexAttribArray");
        glVertexAttribPointer = (PFNGLVERTEXATTRIBPOINTERPROC)load("glVertexAttribPointer");
        glCreateShader = (PFNGLCREATESHADERPROC)load("glCreateShader");
        glShaderSource = (PFNGLSHADERSOURCEPROC)load("glShaderSource");
        glCompileShader = (PFNGLCOMPILESHADERPROC)load("glCompileShader");
        glGetShaderiv = (PFNGLGETSHADERIVPROC)load("glGetShaderiv");
        glGetShaderInfoLog = (PFNGLGETSHADERINFOLOGPROC)load("glGetShaderInfoLog");
        glCreateProgram = (PFNGLCREATEPROGRAMPROC)load("glCreateProgram");
        glAttachShader = (PFNGLATTACHSHADERPROC)load("glAttachShader");
        glLinkProgram = (PFNGLLINKPROGRAMPROC)load("glLinkProgram");
        glGetProgramiv = (PFNGLGETPROGRAMIVPROC)load("glGetProgramiv");
        glGetProgramInfoLog = (PFNGLGETPROGRAMINFOLOGPROC)load("glGetProgramInfoLog");
        glUseProgram = (PFNGLUSEPROGRAMPROC)load("glUseProgram");
        glGetUniformLocation = (PFNGLGETUNIFORMLOCATIONPROC)load("glGetUniformLocation");
        glUniform1i = (PFNGLUNIFORM1IPROC)load("glUniform1i");
        glUniform1f = (PFNGLUNIFORM1FPROC)load("glUniform1f");
        glUniform3f = (PFNGLUNIFORM3FPROC)load("glUniform3f");
        glUniform4f = (PFNGLUNIFORM4FPROC)load("glUniform4f");
        glUniform2i = (PFNGLUNIFORM2IPROC)load("glUniform2i");
        glUniform4i = (PFNGLUNIFORM4IPROC)load("glUniform4i");
        glUniformMatrix3fv = (PFNGLUNIFORMMATRIX3FVPROC)load("glUniformMatrix3fv");
        glUniformMatrix4fv = (PFNGLUNIFORMMATRIX4FVPROC)load("glUniformMatrix4fv");
        glActiveTexture = (PFNGLACTIVETEXTUREPROC)load("glActiveTexture");
        glGenFramebuffers = (PFNGLGENFRAMEBUFFERSPROC)load("glGenFramebuffers");
        glBindFramebuffer = (PFNGLBINDFRAMEBUFFERPROC)load("glBindFramebuffer");
        glFramebufferTexture2D = (PFNGLFRAMEBUFFERTEXTURE2DPROC)load("glFramebufferTexture2D");
        glGenRenderbuffers = (PFNGLGENRENDERBUFFERSPROC)load("glGenRenderbuffers");
        glBindRenderbuffer = (PFNGLBINDRENDERBUFFERPROC)load("glBindRenderbuffer");
        glRenderbufferStorage = (PFNGLRENDERBUFFERSTORAGEPROC)load("glRenderbufferStorage");
        glFramebufferRenderbuffer = (PFNGLFRAMEBUFFERRENDERBUFFERPROC)load("glFramebufferRenderbuffer");
        glCheckFramebufferStatus = (PFNGLCHECKFRAMEBUFFERSTATUSPROC)load("glCheckFramebufferStatus");

        return glGenVertexArrays && glCreateProgram && glGenFramebuffers;
    }

    ~GlHost() {
        if (hglrc) { wglMakeCurrent(nullptr, nullptr); wglDeleteContext(hglrc); }
        if (hwnd && hdc) ReleaseDC(hwnd, hdc);
        if (hwnd) DestroyWindow(hwnd);
    }
};

} // namespace acnl::hle::pica200
