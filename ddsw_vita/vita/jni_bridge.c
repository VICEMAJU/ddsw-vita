#include <psp2/kernel/clib.h>

// -------------------------------------------------------
// JNI Bridge — reimplementa el entorno Java falso
// que el engine UE3 espera encontrar al arrancar.
// En Android estas funciones las provee la JVM.
// En Vita las proveemos nosotros con valores dummy.
// -------------------------------------------------------

// Simula el entorno JNI mínimo que necesita JNI_OnLoad
typedef struct {
    int version;
    void *reserved0;
    void *reserved1;
    void *reserved2;
} FakeJNIEnv;

typedef struct {
    FakeJNIEnv *env;
    void       *reserved;
} FakeJavaVM;

static FakeJNIEnv fake_env = { 0x00010006, NULL, NULL, NULL };
static FakeJavaVM fake_jvm = { &fake_env, NULL };

// Devuelve el JNIEnv falso — el engine lo usa para
// llamar funciones Java que nosotros stubeamos
void *get_fake_jni_env(void) {
    return &fake_env;
}

void *get_fake_jvm(void) {
    return &fake_jvm;
}

// -------------------------------------------------------
// Callbacks que el engine llama via JNI
// para notificar eventos del ciclo de vida
// -------------------------------------------------------

// El engine avisa que terminó de cargar
void movieFinished_callback(const char *name) {
    sceClibPrintf("[DDSW] movieFinished: %s\n", name);
}

// Cambio de orientación de pantalla — fijo landscape
void onSurfaceChanged(int width, int height) {
    sceClibPrintf("[DDSW] onSurfaceChanged: %dx%d\n", width, height);
}

// El engine avisa que está listo para recibir input
void onInputReady(void) {
    sceClibPrintf("[DDSW] Engine listo para input\n");
}

// Pausa y resume — útil para el botón PS de Vita
void onPause(void) {
    sceClibPrintf("[DDSW] onPause\n");
}

void onResume(void) {
    sceClibPrintf("[DDSW] onResume\n");
}