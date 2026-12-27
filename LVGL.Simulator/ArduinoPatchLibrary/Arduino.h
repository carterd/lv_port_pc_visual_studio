//#ifndef _ARDUINO_H_
//#define _ARDUINO_H_

#define ARDUINO_WIN_EMULATION

#include <Windows.h>
#include <Debugapi.h>
#include <string>
//#include <fileapi.h>
namespace windows {
    typedef std::string String;

    typedef std::string _String;
}
using windows::String;

uint32_t millis();

#ifndef _WINDOWS_FS_
#define _WINDOWS_FS_

//
// FileSystem 
//
//
typedef uint32_t DIR;

/* The following are dirent.h definitions are declared here to guarantee
 * consistency where structure may be different with different toolchains
 */
struct dirent {
    char d_name[32 + 1];
    uint8_t d_type;
};

DIR* opendir(const char* dirname);
void closedir(DIR*);
void mkdir(const char* dir_name, uint32_t mode);
dirent* readdir(DIR* dir);

#define S_IRWXU 0
#define S_IRWXG 0
#define S_IRWXO 0
//    DWORD dwAttrib = GetFileAttributesA(dirname);
//    return ((dwAttrib != INVALID_FILE_ATTRIBUTES) && (dwAttrib & FILE_ATTRIBUTE_DIRECTORY) ? (DIR*)dwAttrib : NULL);
//}


//
// ButtonEncoder
//
typedef uint32_t pin_size_t;
typedef enum {
    LOW = 0,
    HIGH = 1,
    CHANGE = 2,
    FALLING = 3,
    RISING = 4,
} PinStatus;

typedef enum {
    INPUT_NORM = 0x0,
    OUTPUT_NORM = 0x1,
    INPUT_PULLUP = 0x2,
    INPUT_PULLDOWN = 0x3,
    OUTPUT_OPENDRAIN = 0x4,
} PinMode;

//
// Serial
// 
class Serial_IMP {
public:
    size_t print(const char* buf) { OutputDebugStringA(buf); return 0; }
    size_t println(const char* buf) { OutputDebugStringA(buf); return 0; }
};
static Serial_IMP Serial;
#endif

//#endif

