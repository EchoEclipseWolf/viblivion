// Horizon has no dynamic loader. volk.c includes this for its default loader, which the Switch build never calls
// (the driver is linked in; VkPlatformSwitch.cpp hands volk its entry point).
#pragma once
#define RTLD_NOW 2
#define RTLD_LOCAL 0
static inline void* dlopen(const char* p, int f) { (void)p; (void)f; return 0; }
static inline void* dlsym(void* h, const char* n) { (void)h; (void)n; return 0; }
static inline int dlclose(void* h) { (void)h; return 0; }