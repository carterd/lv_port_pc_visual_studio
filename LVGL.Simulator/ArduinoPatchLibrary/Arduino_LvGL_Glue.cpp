#include <lvgl.h>
#include <stdio.h>
#include <Windows.h>
#include <Debugapi.h>

#include "Arduino_LvGL_Glue.h"
#include "../lv_drivers/win32drv/win32drv.h"

lv_disp_draw_buf_t Arduino_LvGL_Glue::lv_disp_draw_buf;
lv_disp_drv_t Arduino_LvGL_Glue::lv_disp_drv;
lv_color_t *Arduino_LvGL_Glue::lv_pixel_buf;
lv_indev_drv_t Arduino_LvGL_Glue::lv_indev_drv;
lv_disp_t *Arduino_LvGL_Glue::lv_disp;

#if (LV_USE_LOG)
// Optional LittlevGL debug print function, writes to Serial if debug is
// enabled when calling glue begin() function.
static void lv_debug(lv_log_level_t level, const char *buf) {
    OutputDebugStringA(buf);
}
#endif

// GLUE LIB FUNCTIONS ------------------------------------------------------

// Constructor
/**
 * @brief Construct a new Adafruit_LvGL_Glue::Adafruit_LvGL_Glue object,
 * initializing minimal variables
 *
 */
Arduino_LvGL_Glue::Arduino_LvGL_Glue(void)
    : first_frame(true) , displayCallbackFunc(NULL), inputCallbackFunc(NULL) {
}

// Destructor
/**
 * @brief Destroy the Adafruit_LvGL_Glue::Adafruit_LvGL_Glue object, freeing any
 * memory previously allocated within this library.
 *
 */
Arduino_LvGL_Glue::~Arduino_LvGL_Glue(void) {
  delete[] lv_pixel_buf;
#if defined(ARDUINO_ARCH_SAMD)
  delete zerotimer;
#elif defined(ARDUINO_ARCH_RP2040)
  delete picoTimer;
#endif
  // Probably other stuff that could be deallocated here
}

// begin() function is overloaded for STMPE610 touch, ADC touch, or none.

// Pass in POINTERS to ALREADY INITIALIZED display & touch objects (user code
// should have previously called corresponding begin() functions and checked
// return states before invoking this),
// they are NOT initialized here. Debug arg is
// touch arg can be NULL (or left off) if using LittlevGL as a passive widget
// display.

/**
 * @brief Configure the glue layer and the underlying LvGL code to use the given
 * TFT display driver instance and touchscreen controller
 *
 * @param display Pointer to an **already initialized** display object instance
 * @param displayCallback Pointer to the display callback function
 * @param debug Debug flag to enable debug messages. Only used if LV_USE_LOG is
 * configured in LittleLVGL's lv_conf.h
 * @return LvGLStatus The status of the initialization:
 * * LVGL_OK : Success
 * * LVGL_ERR_TIMER : Failure to set up timers
 * * LVGL_ERR_ALLOC : Failure to allocate memory
 */
LvGLStatus Arduino_LvGL_Glue::begin(Adafruit_GFX *display, DisplayCallback displayCallback, bool debug) {
  return begin(display, displayCallback, (INPUT_TYPE *)NULL, (InputCallback) NULL, LV_INDEV_TYPE_NONE, debug);
}
/**
 * @brief Configure the glue layer and the underlying LvGL code to use the given
 * TFT display driver instance and touchscreen controller
 *
 * @param display Pointer to an **already initialized** display object instance
 * @param displayCallback Pointer to the display callback function
 * @param input Pointer to an **already initialized** input object instance
 * @param inputCallback Pointer to the input callback function
 * @param inputDriverType The type of input device
 * @param debug Debug flag to enable debug messages. Only used if LV_USE_LOG is
 * configured in LittleLVGL's lv_conf.h
 * @return LvGLStatus The status of the initialization:
 * * LVGL_OK : Success
 * * LVGL_ERR_TIMER : Failure to set up timers
 * * LVGL_ERR_ALLOC : Failure to allocate memory
 */
LvGLStatus Arduino_LvGL_Glue::begin(Adafruit_GFX *display, DisplayCallback displayCallback,
                                     INPUT_TYPE *input, InputCallback inputCallback,
                                     lv_indev_type_t inputDriverType,
                                     bool debug) {
  return begin((DISPLAY_TYPE*) display, displayCallback, display->width(), display->height(), input, inputCallback, inputDriverType, debug);
}
/**
 * @brief Configure the glue layer and the underlying LvGL code to use the given
 * TFT display driver and touchscreen controller instances
 *
 * @param display Pointer to an **already initialized** display object instance
 * @param displayCallback Pointer to the display callback function
 * @param displayWidth The width of the display in number of pixels
 * @param displayHeight The height of the display in number of pixels
 * @param input Pointer to an **already initialized** input object instance
 * @param inputCallback Pointer to the input callback function
 * @param inputDriverType The type of input device
 * @param debug Debug flag to enable debug messages. Only used if LV_USE_LOG is
 * configured in LittleLVGL's lv_conf.h
 * @return LvGLStatus The status of the initialization:
 * * LVGL_OK : Success
 * * LVGL_ERR_TIMER : Failure to set up timers
 * * LVGL_ERR_ALLOC : Failure to allocate memory
 */
LvGLStatus Arduino_LvGL_Glue::begin(DISPLAY_TYPE *display, DisplayCallback displayCallback,
                                     int16_t displayWidth, int16_t displayHeight,
                                     INPUT_TYPE *input, InputCallback inputCallback,
                                     lv_indev_type_t inputDrvierType,
                                     bool debug) {
  this->displayCallbackFunc = displayCallback;
  this->inputCallbackFunc = inputCallback;

#if (LV_USE_LOG)
  if (debug) {
    lv_log_register_print_cb(lv_debug); // Register debug print function
  }
#endif

    this->display = display;
    this->input = input;

    this->lv_disp = g_display;
    this->lv_input_dev_ptr = NULL;

    // Possible update of the diver user data if required
    //    lv_disp_drv.user_data = this;

    LvGLStatus status = LVGL_OK;
    return status;
}

/**
 * @brief Provides a callback to the registered external displayCallbackFunc
 *
 * @param disp_drv This is the lv_disp_drv_t display driver structure
 * @param area The area for the display callback
 * @param color_p Pointer to the color pixel array for transferring to the display
 */
void Arduino_LvGL_Glue::displayCallback(lv_disp_drv_t* disp_drv, const lv_area_t* area, lv_color_t* color_p) {
    if (this->displayCallbackFunc != NULL) {
        this->displayCallbackFunc(this, this->display, disp_drv, area, color_p);
    }
}

/**
 * @brief Provides a callback to the registered external inputCallback
 *
 * @param indev_drv This is the input device driver structure
 * @param data Pointer to the data for processing the input device
 */
void Arduino_LvGL_Glue::inputCallback(lv_indev_drv_t* indev_drv, lv_indev_data_t* data) {
    if (this->inputCallbackFunc != NULL) {
        this->inputCallbackFunc(this, this->input, this->display, indev_drv, data);
    }
}
