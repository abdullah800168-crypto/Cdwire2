#include <jni.h>
#include <android/log.h>
#include <dlfcn.h>
#include <cstdint>
#include <string>
#include <vector>

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "cdwire", __VA_ARGS__)

typedef void* (*il2cpp_domain_get_t)();
typedef void* (*il2cpp_domain_assembly_open_t)(void*, const char*);
typedef void* (*il2cpp_assembly_get_image_t)(void*);
typedef void* (*il2cpp_class_from_name_t)(void*, const char*, const char*);
typedef void* (*il2cpp_class_get_method_from_name_t)(void*, const char*, int);
typedef void* (*il2cpp_resolve_icall_t)(const char*);

struct IL2CPP {
    il2cpp_domain_get_t domain_get = nullptr;
    il2cpp_domain_assembly_open_t domain_assembly_open = nullptr;
    il2cpp_assembly_get_image_t assembly_get_image = nullptr;
    il2cpp_class_from_name_t class_from_name = nullptr;
    il2cpp_class_get_method_from_name_t class_get_method_from_name = nullptr;
    il2cpp_resolve_icall_t resolve_icall = nullptr;
    void* domain = nullptr;
    void* image = nullptr;
};

static IL2CPP g_il2cpp;

bool InitIL2CPP() {
    void* h = dlopen("libil2cpp.so", RTLD_NOW);
    if (!h) h = dlopen("libil2cpp.so", RTLD_LAZY);
    if (!h) { LOG("libil2cpp.so not found"); return false; }

    #define RESOLVE(field, name) \
        field = (decltype(field))dlsym(h, name); \
        if (!field) { LOG("missing %s", name); return false; }

    RESOLVE(g_il2cpp.domain_get, "il2cpp_domain_get")
    RESOLVE(g_il2cpp.domain_assembly_open, "il2cpp_domain_assembly_open")
    RESOLVE(g_il2cpp.assembly_get_image, "il2cpp_assembly_get_image")
    RESOLVE(g_il2cpp.class_from_name, "il2cpp_class_from_name")
    RESOLVE(g_il2cpp.class_get_method_from_name, "il2cpp_class_get_method_from_name")
    RESOLVE(g_il2cpp.resolve_icall, "il2cpp_resolve_icall")

    g_il2cpp.domain = g_il2cpp.domain_get();
    void* asm_ = g_il2cpp.domain_assembly_open(g_il2cpp.domain, "Assembly-CSharp.dll");
    if (!asm_) { LOG("assembly not found"); return false; }
    g_il2cpp.image = g_il2cpp.assembly_get_image(asm_);
    LOG("il2cpp ready");
    return true;
}

void* GetMethod(const char* ns, const char* cls, const char* meth, int args) {
    void* c = g_il2cpp.class_from_name(g_il2cpp.image, ns, cls);
    if (!c) { LOG("class not found %s.%s", ns, cls); return nullptr; }
    void* m = g_il2cpp.class_get_method_from_name(c, meth, args);
    if (!m) LOG("method not found %s", meth);
    return m;
}
