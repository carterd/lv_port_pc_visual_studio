#ifndef _DISPLAY_DEVICE_H_
#define _DISPLAY_DEVICE_H_

#include <Arduino_LvGL_Glue.h>
#include <LvglInputs/Arduino_ButtonEncoder_LvGL_Input.h>


///////////////////////////////////////////////////////////////////////////////////////////////////
// Config of the Display for T-DISPLAY
///////////////////////////////////////////////////////////////////////////////////////////////////

// Bluetooth
//
#define BLE_CONNECTION_REQUIRES_SCAN_STOP false

// Encoder
//
Arduino_ButtonEncoder_LvGL_Input* encoderInit() {
    return NULL;
}

// Display
//
#define DISPLAY_WIDTH 170
#define DISPLAY_HEIGHT 320

LvGL_DisplayBase* displayInit() {
    static LvGL_DisplayBase displayBase;
    displayBase.height = DISPLAY_HEIGHT;
    displayBase.width = DISPLAY_WIDTH;
    return &displayBase;
}

void displaySetContrast(void* display, int contrastLevel) {
    switch (contrastLevel) {
    case 0:
        contrastLevel = 0x08;
        break;
    case 1:
        contrastLevel = 0x7F;
        break;
    case 2:
        contrastLevel = 0xFF;
        break;
    }
}

#include <Fonts/PixelOperator8pt7b.h>
#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\themes\lv_theme_TDISPLAY_S3.h"
#include <Utilities/Adafruit_To_LvGL_Font.h>
#include "lvgl\src\font\lv_font.h"

//lv_theme_t* themeInit(lv_disp_t *disp) {
//    return lv_theme_default_init(disp, lv_color_make(0xff,0xff,0xff), lv_color_make(0xff,0x80,0x80), true, &lv_font_montserrat_28);
//}
lv_theme_t* themeInit(lv_disp_t* disp) {
    return lv_theme_tdisplay_s3_init(disp, true, &lv_font_montserrat_20);
}

void displayfillCircle(unsigned long radius) {
    
}

// File System
//
#define FS_FILE_PREFIX "C:\\tmp"
#define FS_SEPARATOR "\\"

bool FileSystem::init() {
    return true;
}

bool FileSystem::openDir(const char* dirPath) {
    this->dir = opendir(dirPath);
    if (this->dir) return true;
    return false;
}

bool FileSystem::closeDir() {
    if (this->dir) {
        closedir((DIR*)this->dir);
        return true;
    }
    return false;
}
bool FileSystem::mkDir(const char* dirPath) {
    return true;
}

bool FileSystem::readDir(char* fileName, int maxFileName) {
    static struct dirent* pDirent;
    if ((pDirent = readdir((DIR*)(this->dir))) == NULL) {
        return false;
    }
    strncpy(fileName, pDirent->d_name, maxFileName - 1);
    fileName[maxFileName - 1] = 0x00;
    return true;
}

bool FileSystem::openFile(const char* filePath, const char* mode) {
    this->file = fopen(filePath, mode);
    if (this->file) return true;
    return false;
}

bool FileSystem::readFile(void* buffer, size_t size, size_t n) {
    return fread(buffer, size, n, (FILE*)(this->file)) == n;
}
bool FileSystem::writeFile(const void* buffer, size_t size, size_t n) {
    return fwrite(buffer, size, n, (FILE*)(this->file)) == n;
}
bool FileSystem::closeFile() {
    fclose((FILE*)this->file);
    return true;
}

#endif
