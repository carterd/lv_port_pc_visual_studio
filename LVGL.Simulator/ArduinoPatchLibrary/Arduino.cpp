#include "Arduino.h"

#include <windows.h>
#include <sysinfoapi.h>
#include <iostream>
#include <wchar.h>

#define SPEED_FACTOR 1

uint32_t millis() {
    SYSTEMTIME st;
    GetSystemTime(&st);
    return (st.wHour * 1000 * 60 * 60 + 
    st.wMinute * 1000 * 60 +
    st.wSecond * 1000 +
    st.wMilliseconds) * SPEED_FACTOR;
}

static const char* dirname_saves;
DIR* opendir(const char* dirname) {
    dirname_saves = dirname;
    return (DIR*)dirname_saves;
}

void closedir(DIR*) {

}

void mkdir(const char* dir_name, uint32_t mode) {

}

dirent* readdir(DIR* dir) {
    static WIN32_FIND_DATA data;
    static HANDLE hFind = INVALID_HANDLE_VALUE;
    static dirent result;
    if (hFind == INVALID_HANDLE_VALUE) {
        wchar_t* wString = new wchar_t[4096];
        MultiByteToWideChar(CP_ACP, 0, dirname_saves, -1, wString, 4096);
        wcsncat(wString, L"\\*.txt", 10);
        hFind = FindFirstFile(wString, &data);
    }
    else {
        if (!FindNextFile(hFind, &data)) {
            FindClose(hFind);
            return NULL;
        }
    }

    WideCharToMultiByte(CP_ACP, 0, data.cFileName, -1, result.d_name, 32, NULL, NULL);
    return &result;
}
