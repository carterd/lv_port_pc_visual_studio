#include <lvgl.h>
#include "Adafruit-GFX-Library/Adafruit_GFX.h"
#include <Adafruit_LvGL_Glue/src/Fonts/PixelOperator8pt7b.h>
#include <Adafruit_LvGL_Glue/src/LvglThemes/lv_theme_binary.h>
#include <Adafruit_LvGL_Glue/src/LvglFonts/lv_font_symbols_8.h>
#include <Adafruit_LvGL_Glue/src/Utilities/Adafruit_To_LvGL_Font.h>

#include "LvglGui.h"


/**
 * @brief Adafruit displayGlue static
 */
Adafruit_LvGL_Glue displayGlue;

/**
 * @brief lv_font generated from an Adafruit font static
 */
lv_font_t myAdaFont = {};

lv_obj_t* buttonLabelBar;
lv_obj_t* leftButtonBarPart;
lv_obj_t* midButtonBarPart;
lv_obj_t* rightButtonBarPart;

/**
 * @brief Set up the components of the LVGL display
 * 
 */
void lvgl_setup() {
    // LvGL Glue (maybe take out)
    lv_disp_t *display = displayGlue.getLvDisplay();

    // Set up correct display theme and rotation
    adafruitToLvGLFont(&PixelOperator8pt7b, &myAdaFont, &lv_font_symbols_8);
    lv_theme_t* binary_theme = lv_theme_binary_init(NULL, true, &myAdaFont);
    lv_disp_set_rotation(NULL, LV_DISP_ROT_180);
    lv_disp_set_theme(NULL, binary_theme);

    lv_obj_t *screen_obj = lv_scr_act();

    // style to make black and whitebackround and text
    static lv_style_t style;
    lv_style_init(&style);
    lv_style_set_bg_opa(&style, LV_OPA_COVER);
    lv_style_set_bg_color(&style, lv_color_white());
    lv_style_set_text_color(&style, lv_color_black());

    // add button label bar
    buttonLabelBar = lv_obj_create(screen_obj);
    lv_obj_set_size(buttonLabelBar, 64, 10);
    lv_obj_add_style(buttonLabelBar, &style, 0);
    lv_obj_set_style_width(buttonLabelBar, 0, LV_PART_SCROLLBAR);
    lv_obj_align(buttonLabelBar, LV_ALIGN_BOTTOM_MID, 0, 0);
    
    // add button part on the left
    leftButtonBarPart = lv_obj_create(buttonLabelBar);
    lv_obj_set_size(leftButtonBarPart, 30, 8);
    lv_obj_align(leftButtonBarPart, LV_ALIGN_LEFT_MID, 0, 0);

    // add button part in the center
    midButtonBarPart = lv_obj_create(buttonLabelBar);
    lv_obj_set_size(midButtonBarPart, 30, 8);    
    lv_obj_align(midButtonBarPart, LV_ALIGN_CENTER, 0, 0);

    // add button part on the right
    rightButtonBarPart = lv_obj_create(buttonLabelBar);
    lv_obj_set_size(rightButtonBarPart, 30, 8);
    lv_obj_align(rightButtonBarPart, LV_ALIGN_RIGHT_MID, 0, 0);


    //label =  lv_label_create(leftButtonBarPart);
    //lv_label_set_text(label, LV_SYMBOL_UP);
    //lv_obj_align(label, LV_ALIGN_CENTER, 0, 0 );




    




  


}
void labelBottomBarUpDown() {
    lv_obj_t* label;
    label = lv_label_create(rightButtonBarPart);
    lv_label_set_text(label, LV_SYMBOL_DOWN);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    label = lv_label_create(leftButtonBarPart);
    lv_label_set_text(label, LV_SYMBOL_UP);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    label = lv_label_create(midButtonBarPart);
    lv_label_set_text(label, LV_SYMBOL_OK);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
}
