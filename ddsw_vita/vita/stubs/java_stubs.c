#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/clib.h>

// -------------------------------------------------------
// CallJava_* — callbacks que UE3 llama hacia la Activity
// de Android. En Vita no hay Activity así que la mayoría
// son stubs vacíos o redireccionados.
// -------------------------------------------------------

// Publicidad — vacías, no hay ads en Vita
void CallJava_HideAds(void)  {}
void CallJava_ShowAds(void)  {}

// Web — vacía
void CallJava_ShowWebPage(const char *url) {
    sceClibPrintf("[DDSW] ShowWebPage ignorado: %s\n", url);
}

// Splash screen de carga — vacía, Vita no la necesita
void CallJava_HideSplash(void) {}

// Cerrar el juego
void CallJava_ShutDownApp(void) {
    sceClibPrintf("[DDSW] ShutDownApp llamado\n");
    sceKernelExitProcess(0);
}

// Videos de intro — por ahora los salteamos
// Cuando se llama notificamos al engine que terminó
void CallJava_StartMovie(const char *name) {
    sceClibPrintf("[DDSW] StartMovie: %s (salteado)\n", name);
    // Más adelante llamar movieFinished acá
}

void CallJava_StopMovie(void) {}

// Teclado virtual — opcional para más adelante
void CallJava_ShowKeyboard(const char *text, int maxLen) {
    sceClibPrintf("[DDSW] ShowKeyboard ignorado\n");
}

void CallJava_HideKeyboard(void) {}

// Compras in-app — vacías, no hay store en Vita homebrew
void CallJava_PurchaseItem(const char *sku) {
    sceClibPrintf("[DDSW] PurchaseItem ignorado: %s\n", sku);
}

void CallJava_RestorePurchases(void) {}
void contentPurchased(const char *sku) {}

// Audio — conectadas a audio.c más adelante
// Por ahora vacías para que el engine no crashee
void CallJava_StartSong(const char *name, int loop) {
    sceClibPrintf("[DDSW] StartSong: %s loop=%d\n", name, loop);
    // TODO: conectar con audio.c
}

void CallJava_StopSong(int fade) {
    sceClibPrintf("[DDSW] StopSong fade=%d\n", fade);
    // TODO: conectar con audio.c
}

void CallJava_PauseSong(void) {}
void CallJava_ResumeSong(void) {}

// Network — vacías por ahora
void CallJava_NetworkUpdate(void) {}
void CallJava_OpenURL(const char *url) {}

// Stats y achievements — vacíos
void CallJava_UnlockAchievement(const char *id) {}
void CallJava_UpdateLeaderboard(const char *id, int score) {}
void CallJava_ShowSystemStats(void) {}