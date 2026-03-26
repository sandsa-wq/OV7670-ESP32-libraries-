#include <Arduino.h>
#include "OV7670Camera.h"
#include "esp32-hal-ledc.h""

OV7670Camera::OV7670Camera(int xclk, int pclk, int vsync, int href,
                           int d0, int d1, int d2, int d3,
                           int d4, int d5, int d6, int d7,
                           int sioc, int siod)
{
    _xclk = xclk;
    _pclk = pclk;
    _vsync = vsync;
    _href = href;

    _d0 = d0;
    _d1 = d1;
    _d2 = d2;
    _d3 = d3;
    _d4 = d4;
    _d5 = d5;
    _d6 = d6;
    _d7 = d7;

    _sioc = sioc;
    _siod = siod;
}

void OV7670Camera::begin(Resolution res) {
    pinMode(_vsync, INPUT);
    pinMode(_href, INPUT);
    pinMode(_pclk, INPUT);

    pinMode(_d0, INPUT);
    pinMode(_d1, INPUT);
    pinMode(_d2, INPUT);
    pinMode(_d3, INPUT);
    pinMode(_d4, INPUT);
    pinMode(_d5, INPUT);
    pinMode(_d6, INPUT);
    pinMode(_d7, INPUT);

#ifdef ESP32
    #include "esp32-hal-ledc.h"
    ledcSetup(0, 10000000, 8);
    ledcAttachPin(_xclk, 0);
#endif
}

uint8_t* OV7670Camera::captureRGB565() {
    static uint8_t frame[160 * 120 * 2];
    int index = 0;

    // Aspetta inizio frame
    while (digitalRead(_vsync) == HIGH);
    while (digitalRead(_vsync) == LOW);

    for (int y = 0; y < 120; y++) {

        while (digitalRead(_href) == LOW);

        for (int x = 0; x < 160; x++) {

            while (digitalRead(_pclk) == LOW);

            uint8_t high =
                (digitalRead(_d7) << 7) |
                (digitalRead(_d6) << 6) |
                (digitalRead(_d5) << 5) |
                (digitalRead(_d4) << 4) |
                (digitalRead(_d3) << 3) |
                (digitalRead(_d2) << 2) |
                (digitalRead(_d1) << 1) |
                (digitalRead(_d0));

            while (digitalRead(_pclk) == HIGH);
            while (digitalRead(_pclk) == LOW);

            uint8_t low =
                (digitalRead(_d7) << 7) |
                (digitalRead(_d6) << 6) |
                (digitalRead(_d5) << 5) |
                (digitalRead(_d4) << 4) |
                (digitalRead(_d3) << 3) |
                (digitalRead(_d2) << 2) |
                (digitalRead(_d1) << 1) |
                (digitalRead(_d0));

            frame[index++] = high;
            frame[index++] = low;
        }

        while (digitalRead(_href) == HIGH);
    }

    return frame;
}

void OV7670Camera::sendBMP(Stream &client, uint8_t* frame) {
    uint32_t fileSize = 54 + 160 * 120 * 2;

    uint8_t header[54] = {
        'B','M',
        (uint8_t)(fileSize),
        (uint8_t)(fileSize >> 8),
        (uint8_t)(fileSize >> 16),
        (uint8_t)(fileSize >> 24),
        0,0,0,0,
        54,0,0,0,
        40,0,0,0,

        (uint8_t)(160),
        (uint8_t)(160 >> 8),
        (uint8_t)(160 >> 16),
        (uint8_t)(160 >> 24),

        (uint8_t)(120),
        (uint8_t)(120 >> 8),
        (uint8_t)(120 >> 16),
        (uint8_t)(120 >> 24),

        1,0,
        16,0,
        0,0,0,0,
        0,0,0,0,
        0,0,0,0,
        0,0,0,0,
        0,0,0,0,
        0,0,0,0
    };

    client.write(header, 54);
    client.write(frame, 160 * 120 * 2);
}
