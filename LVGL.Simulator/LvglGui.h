#ifndef _LVGL_GUI_H_
#define _LVGL_GUI_H_

#include <Adafruit_LvGL_Glue.h>

// Static global values
extern lv_font_t myAdaFont;
extern Adafruit_LvGL_Glue displayGlue;

void lvgl_setup();
void labelBottomBarUpDown();
#endif
