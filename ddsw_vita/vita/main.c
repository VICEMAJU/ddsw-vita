#include <psp2/kernel/processmgr.h>
#include <psp2/display.h>
#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/kernel/clib.h>

// Punteros a las funciones exportadas por libDunDef-Android.so
static void (*JNI_OnLoad)(void *jvm, void *reserved);
static void (*Post_Init_Update)(void *env, void *obj, int w, int h);

// Declaradas en los otros archivos
void init_input(void);
void init_audio(void);
void handle_input(void);

int main() {
    // 1. Cargar el .so en memoria
    // (so_load va acá cuando integremos el SO Loader)

    // 2. Llamar al init del engine
    if (JNI_OnLoad) {
        JNI_OnLoad(NULL, NULL);
    }

    // 3. Decirle al engine la resolución de Vita
    if (Post_Init_Update) {
        Post_Init_Update(NULL, NULL, 960, 544);
    }

    // 4. Inicializar audio e input
    init_audio();
    init_input();

    // 5. Loop principal
    while (1) {
        handle_input();
        sceDisplayWaitVblankStart();
    }

    sceKernelExitProcess(0);
    return 0;
}