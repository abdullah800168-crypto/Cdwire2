#include <jni.h>
#include <android/log.h>
#include <dlfcn.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <pthread.h>
#include <unistd.h>
#include <dobby.h>

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "cdwire", __VA_ARGS__)

extern bool InitIL2CPP();
extern void InstallHooks();
extern void InitImGuiGL(EGLDisplay, EGLSurface);
extern void RenderMenu(bool* open);

typedef EGLBoolean (*eglSwapBuffers_t)(EGLDisplay, EGLSurface);
static eglSwapBuffers_t o_eglSwapBuffers = nullptr;
static EGLDisplay g_dpy = EGL_NO_DISPLAY;
static EGLSurface g_surf = EGL_NO_SURFACE;

static EGLBoolean hk_eglSwapBuffers(EGLDisplay dpy, EGLSurface surf) {
    if (!g_dpy) {
        g_dpy = dpy; g_surf = surf;
        InitImGuiGL(dpy, surf);
    }
    EGLint w = 0, h = 0;
    eglQuerySurface(dpy, surf, EGL_WIDTH, &w);
    eglQuerySurface(dpy, surf, EGL_HEIGHT, &h);
    static bool open = true;
    RenderMenu(&open);
    return o_eglSwapBuffers(dpy, surf);
}

__attribute__((constructor))
static void OnLoad() {
    LOG("CD WIRE loaded");
    bool ready = false;
    for (int i = 0; i < 60; ++i) {
        if (dlopen("libil2cpp.so", RTLD_NOW | RTLD_NOLOAD)) { ready = true; break; }
        usleep(500000);
    }
    if (ready && InitIL2CPP()) {
        InstallHooks();
    } else {
        LOG("failed to init il2cpp");
    }
    void* sym = dlsym(RTLD_DEFAULT, "eglSwapBuffers");
    if (sym) {
        DobbyHook(sym, (void*)hk_eglSwapBuffers, (void**)&o_eglSwapBuffers);
        LOG("eglSwapBuffers hooked");
    } else {
        LOG("failed to hook eglSwapBuffers");
    }
}
