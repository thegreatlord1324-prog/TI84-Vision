#include <graphx.h>
#include <keypadc.h>
#include <srldrvce.h>
#include <usbdrvce.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

static srl_device_t serial;
static uint8_t serial_buffer[1024];
static bool connected, waiting, dirty = true;
static char response[480] = "Connect the FTDI adapter.";
static char incoming[480];
static size_t received;
static size_t top;

static void show(const char *message) {
    strncpy(response, message, sizeof response - 1);
    response[sizeof response - 1] = 0;
    top = 0;
    dirty = true;
}

static usb_error_t usb_event(usb_event_t event, void *data,
                             usb_callback_data_t *context) {
    usb_error_t status = srl_UsbEventCallback(event, data, context);
    if (status != USB_SUCCESS) return status;
    if (usb_GetRole() & USB_ROLE_DEVICE) return USB_SUCCESS;
    if (event == USB_DEVICE_CONNECTED_EVENT) {
        usb_ResetDevice(data);
    } else if (event == USB_DEVICE_ENABLED_EVENT && !connected) {
        connected = srl_Open(&serial, data, serial_buffer, sizeof serial_buffer,
                             SRL_INTERFACE_ANY, 9600) == 0;
        show(connected ? "Camera link ready. Press 4 to test." :
                         "USB connected. Serial adapter could not open.");
    } else if (event == USB_DEVICE_DISCONNECTED_EVENT &&
               connected && data == serial.dev) {
        srl_Close(&serial);
        connected = waiting = false;
        received = 0;
        show("Adapter disconnected.");
    }
    return USB_SUCCESS;
}

static void send(const char *command) {
    if (!connected || waiting) return;
    int written = srl_Write(&serial, command, strlen(command));
    waiting = written == (int)strlen(command);
    show(waiting ? "Waiting for camera / AI..." : "Serial write failed.");
}

static void read_reply(void) {
    char bytes[64];
    int count = srl_Read(&serial, bytes, sizeof bytes);
    if (count < 0) {
        srl_Close(&serial);
        connected = waiting = false;
        received = 0;
        show("Serial read failed. Unplug and reconnect.");
        return;
    }
    for (int i = 0; i < count; i++) {
        char value = bytes[i];
        if (value == '\n') {
            incoming[received] = 0;
            if (waiting) {
                show(strncmp(incoming, "OK ", 3) == 0 ? incoming + 3 : incoming);
                waiting = false;
            }
            received = 0;
        } else if (value >= 32 && value <= 126 && received < sizeof incoming - 1) {
            incoming[received++] = value;
        }
    }
}

static size_t draw(void) {
    gfx_FillScreen(255);
    gfx_SetTextFGColor(0);
    gfx_PrintStringXY("TI-84 Vision", 8, 8);
    gfx_PrintStringXY("1 Explain   2 Hint   3 Describe   4 Test", 8, 26);
    gfx_PrintStringXY("Up/Down scroll    CLEAR exit", 8, 220);
    size_t line = 0;
    const char *p = response;
    while (*p) {
        size_t count = strlen(p);
        if (count > 37) {
            count = 37;
            while (count > 0 && p[count] != ' ') count--;
            if (count == 0) count = 37;
        }
        if (line >= top && line < top + 10) {
            char row[38];
            memcpy(row, p, count);
            row[count] = 0;
            gfx_PrintStringXY(row, 8, 48 + 16 * (line - top));
        }
        p += count;
        while (*p == ' ') p++;
        line++;
    }
    dirty = false;
    return line;
}

int main(void) {
    gfx_Begin();
    if (usb_Init(usb_event, NULL, NULL, USB_DEFAULT_INIT_FLAGS) != USB_SUCCESS) {
        usb_Cleanup();
        show("USB initialization failed. Press CLEAR.");
        draw();
        do { kb_Scan(); } while (!kb_IsDown(kb_KeyClear));
        gfx_End();
        return 1;
    }
    unsigned last = 0;
    size_t lines = 0;
    for (;;) {
        usb_HandleEvents();
        if (connected) read_reply();
        kb_Scan();
        if (kb_IsDown(kb_KeyClear)) break;
        unsigned keys = kb_IsDown(kb_Key1) ? 1 : kb_IsDown(kb_Key2) ? 2 :
                        kb_IsDown(kb_Key3) ? 3 : kb_IsDown(kb_Key4) ? 4 :
                        kb_IsDown(kb_KeyUp) ? 5 : kb_IsDown(kb_KeyDown) ? 6 : 0;
        if (keys && keys != last) {
            switch (keys) {
                case 1: send("EXPLAIN\n"); break;
                case 2: send("HINT\n"); break;
                case 3: send("DESCRIBE\n"); break;
                case 4: send("PING\n"); break;
                case 5: if (top) { top--; dirty = true; } break;
                case 6: if (top + 10 < lines) { top++; dirty = true; } break;
            }
        }
        last = keys;
        if (dirty) lines = draw();
    }
    if (connected) srl_Close(&serial);
    usb_Cleanup();
    gfx_End();
    return 0;
}
