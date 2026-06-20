#include <psp2/ctrl.h>
#include <psp2/touch.h>
#include <psp2/kernel/clib.h>

// Keycodes de Android que el engine de UE3 espera
#define AKEYCODE_BUTTON_A     96
#define AKEYCODE_BUTTON_B     97
#define AKEYCODE_BUTTON_X     99
#define AKEYCODE_BUTTON_Y     100
#define AKEYCODE_BUTTON_L1    102
#define AKEYCODE_BUTTON_R1    103
#define AKEYCODE_BUTTON_START 108
#define AKEYCODE_BUTTON_SELECT 109
#define AKEYCODE_BACK          4

#define ACTION_DOWN 0
#define ACTION_UP   1

// Punteros a las funciones de input del .so
static void (*so_keyEvent)(void*, void*, int, int, int);
static void (*so_AxisEvent)(void*, void*, float, float, int);
static void (*so_inputEvent)(void*, void*, int, int, int, int);

// Estado anterior de botones para detectar cambios
static unsigned int prev_buttons = 0;

void init_input(void) {
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG_WIDE);
    sceTouchSetSamplingState(SCE_TOUCH_PORT_FRONT,
        SCE_TOUCH_SAMPLING_STATE_START);

    // TODO: resolver estas funciones con so_find_addr
    // cuando integremos el SO Loader
    so_keyEvent   = NULL;
    so_AxisEvent  = NULL;
    so_inputEvent = NULL;

    sceClibPrintf("[DDSW] Input inicializado\n");
}

// Manda un evento de boton al engine
static void send_key(int keycode, unsigned int buttons,
                     unsigned int mask) {
    if (!so_keyEvent) return;
    if (buttons & mask)
        so_keyEvent(NULL, NULL, keycode, ACTION_DOWN, 0);
    else
        so_keyEvent(NULL, NULL, keycode, ACTION_UP, 0);
}

void handle_input(void) {
    SceCtrlData pad;
    sceCtrlReadBufferedPositive(0, &pad, 1);

    unsigned int changed = pad.buttons ^ prev_buttons;

    // Solo procesar si cambió algo
    if (changed) {
        if (changed & SCE_CTRL_CROSS)
            send_key(AKEYCODE_BUTTON_A,  pad.buttons, SCE_CTRL_CROSS);
        if (changed & SCE_CTRL_CIRCLE)
            send_key(AKEYCODE_BUTTON_B,  pad.buttons, SCE_CTRL_CIRCLE);
        if (changed & SCE_CTRL_SQUARE)
            send_key(AKEYCODE_BUTTON_X,  pad.buttons, SCE_CTRL_SQUARE);
        if (changed & SCE_CTRL_TRIANGLE)
            send_key(AKEYCODE_BUTTON_Y,  pad.buttons, SCE_CTRL_TRIANGLE);
        if (changed & SCE_CTRL_L1)
            send_key(AKEYCODE_BUTTON_L1, pad.buttons, SCE_CTRL_L1);
        if (changed & SCE_CTRL_R1)
            send_key(AKEYCODE_BUTTON_R1, pad.buttons, SCE_CTRL_R1);
        if (changed & SCE_CTRL_START)
            send_key(AKEYCODE_BUTTON_START,  pad.buttons, SCE_CTRL_START);
        if (changed & SCE_CTRL_SELECT)
            send_key(AKEYCODE_BUTTON_SELECT, pad.buttons, SCE_CTRL_SELECT);

        prev_buttons = pad.buttons;
    }

    // Sticks analogicos — normalizar 0-255 a -1.0 / 1.0
    if (so_AxisEvent) {
        float lx = (pad.lx - 128) / 128.0f;
        float ly = (pad.ly - 128) / 128.0f;
        float rx = (pad.rx - 128) / 128.0f;
        float ry = (pad.ry - 128) / 128.0f;

        // Deadzone para evitar drift
        if (lx < -0.05f || lx > 0.05f || ly < -0.05f || ly > 0.05f)
            so_AxisEvent(NULL, NULL, lx, ly, 0); // stick izquierdo

        if (rx < -0.05f || rx > 0.05f || ry < -0.05f || ry > 0.05f)
            so_AxisEvent(NULL, NULL, rx, ry, 1); // stick derecho
    }

    // Touch frontal
    if (so_inputEvent) {
        SceTouchData touch;
        sceTouchRead(SCE_TOUCH_PORT_FRONT, &touch, 1);

        for (int i = 0; i < touch.reportNum && i < 4; i++) {
            // Vita reporta coordenadas dobles, dividir por 2
            int x = touch.report[i].x / 2;
            int y = touch.report[i].y / 2;
            so_inputEvent(NULL, NULL, x, y, ACTION_DOWN, i);
        }
    }
}