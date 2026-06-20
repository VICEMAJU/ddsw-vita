#include <psp2/audioout.h>
#include <psp2/kernel/clib.h>

// Puerto de audio de Vita
static int audio_port = -1;

void init_audio(void) {
    audio_port = sceAudioOutOpenPort(
        SCE_AUDIO_OUT_PORT_TYPE_MAIN,
        1024,   // samples por buffer
        48000,  // frecuencia de muestreo
        SCE_AUDIO_OUT_MODE_STEREO
    );

    if (audio_port < 0) {
        sceClibPrintf("[DDSW] Error abriendo puerto de audio: %d\n",
            audio_port);
    } else {
        sceClibPrintf("[DDSW] Audio inicializado en puerto %d\n",
            audio_port);
    }
}

void audio_play_song(const char *name, int loop) {
    // TODO: implementar reproducción de música
    // Por ahora solo logueamos para saber qué pide el engine
    sceClibPrintf("[DDSW] audio_play_song: %s loop=%d\n", name, loop);
}

void audio_stop_song(int fade) {
    sceClibPrintf("[DDSW] audio_stop_song fade=%d\n", fade);
}

void audio_cleanup(void) {
    if (audio_port >= 0) {
        sceAudioOutReleasePort(audio_port);
        audio_port = -1;
    }
}