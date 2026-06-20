#include <psp2/kernel/clib.h>
#include <psp2/io/fcntl.h>
#include <stdlib.h>
#include <string.h>

// -------------------------------------------------------
// liblog.so — Android logging, lo redirigimos a nada
// -------------------------------------------------------
int __android_log_print(int prio, const char *tag, const char *fmt, ...) {
    return 0;
}

int __android_log_write(int prio, const char *tag, const char *text) {
    return 0;
}

// -------------------------------------------------------
// libdl.so — dynamic linking
// Interceptamos la carga de libOpenSLES que el juego
// pide en runtime via dlopen
// -------------------------------------------------------
void *dlopen(const char *filename, int flags) {
    if (filename && strstr(filename, "libOpenSLES")) {
        return (void *)0xDEAD0001;
    }
    return NULL;
}

void *dlsym(void *handle, const char *symbol) {
    // Audio — lo conectamos en audio.c más adelante
    if ((int)(size_t)handle == 0xDEAD0001) {
        if (strcmp(symbol, "slCreateEngine") == 0) return NULL; // por ahora NULL
    }
    return NULL;
}

int dlclose(void *handle) { return 0; }
char *dlerror(void) { return NULL; }

// -------------------------------------------------------
// AAssetManager — sistema de archivos del juego
// Lee los assets desde ux0:app/DDSW00001/assets/
// -------------------------------------------------------
typedef struct {
    SceUID fd;
} VitaAsset;

void *AAssetManager_fromJava(void *env, void *assetManager) {
    return (void *)1;
}

void *AAssetManager_open(void *mgr, const char *filename, int mode) {
    char path[512];
    sceClibSnprintf(path, sizeof(path),
        "ux0:app/DDSW00001/assets/%s", filename);

    SceUID fd = sceIoOpen(path, SCE_O_RDONLY, 0);
    if (fd < 0) {
        sceClibPrintf("[DDSW] AAsset no encontrado: %s\n", path);
        return NULL;
    }

    VitaAsset *a = malloc(sizeof(VitaAsset));
    a->fd = fd;
    return a;
}

int AAsset_read(void *asset, void *buf, size_t count) {
    VitaAsset *a = (VitaAsset *)asset;
    return sceIoRead(a->fd, buf, count);
}

long AAsset_seek(void *asset, long offset, int whence) {
    VitaAsset *a = (VitaAsset *)asset;
    return (long)sceIoLseek(a->fd, offset, whence);
}

long AAsset_getLength(void *asset) {
    VitaAsset *a = (VitaAsset *)asset;
    SceOff cur = sceIoLseek(a->fd, 0, SCE_SEEK_CUR);
    SceOff end = sceIoLseek(a->fd, 0, SCE_SEEK_END);
    sceIoLseek(a->fd, cur, SCE_SEEK_SET);
    return (long)end;
}

void AAsset_close(void *asset) {
    VitaAsset *a = (VitaAsset *)asset;
    sceIoClose(a->fd);
    free(a);
}

// -------------------------------------------------------
// Misc stubs — funciones que el .so llama pero
// en Vita no tienen equivalente
// -------------------------------------------------------
int pthread_create(void *thread, void *attr, void *(*start)(void*), void *arg) {
    return 0;
}

int pthread_join(void *thread, void **retval) { return 0; }
int pthread_mutex_lock(void *mutex) { return 0; }
int pthread_mutex_unlock(void *mutex) { return 0; }
int pthread_mutex_init(void *mutex, void *attr) { return 0; }
int pthread_mutex_destroy(void *mutex) { return 0; }