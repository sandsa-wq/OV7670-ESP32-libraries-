#ifndef OV7670_CAMERA_H
#define OV7670_CAMERA_H

#include <Arduino.h>

class OV7670Camera {
public:

    enum Resolution {
        QVGA_320x240,
        QQVGA_160x120
    };

    OV7670Camera(int xclk, int pclk, int vsync, int href,
                 int d0, int d1, int d2, int d3,
                 int d4, int d5, int d6, int d7,
                 int sioc, int siod);

    void begin(Resolution res);
    uint8_t* captureRGB565();
    void sendBMP(Stream &client, uint8_t* frame);

private:
    int _xclk, _pclk, _vsync, _href;
    int _d0, _d1, _d2, _d3;
    int _d4, _d5, _d6, _d7;
    int _sioc, _siod;
};

#endif
