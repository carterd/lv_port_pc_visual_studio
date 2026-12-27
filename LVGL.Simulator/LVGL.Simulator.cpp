/*
 * PROJECT:   LVGL PC Simulator using Visual Studio
 * FILE:      LVGL.Simulator.cpp
 * PURPOSE:   Implementation for LVGL ported to Windows Desktop
 *
 * LICENSE:   The MIT License
 *
 * DEVELOPER: Mouri_Naruto (Mouri_Naruto AT Outlook.com)
 */

#include <Windows.h>


#include "resource.h"

#if _MSC_VER >= 1200
 // Disable compilation warnings.
#pragma warning(push)
// nonstandard extension used : bit field types other than int
#pragma warning(disable:4214)
// 'conversion' conversion from 'type1' to 'type2', possible loss of data
#pragma warning(disable:4244)
#endif

#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_bin_demo_widgets.h"
#include "lv_drivers/win32drv/win32drv.h"


#include "Adafruit-GFX-Library/Adafruit_GFX.h"
#include "Arduino_LvGL_Glue/src/Fonts/PixelOperator8pt7b.h"
#include "Arduino_LvGL_Glue/src/LvglFonts/lv_font_symbols_8.h"
#include "Arduino_LvGL_Glue/src/LvglThemes/lv_theme_binary.h"
#include "Arduino_LvGL_Glue/src/Utilities/Adafruit_To_LvGL_Font.h"
#include "Arduino_LvGL_Glue/src/Arduino_LvGL_Glue.h"

#if _MSC_VER >= 1200
// Restore compilation warnings.
#pragma warning(pop)
#endif

#include <stdio.h>

//#include "lvgl_list_sh110x.h"
#include "PressButton.h"
#include "Spanner.h"

#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\LvglGui.h"
#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\gui\ScrollMenu.h"
#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\gui\ScrollMenuItem.h"
#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\gui\ButtonLabelBar.h"
#include "..\..\..\..\Arduino\BTSpecializedDisplay\src\gui\BluetoothScanList.h"
#include "ArduinoPatchLibrary\ArduinoBLETester.h"
#include "ArduinoPatchLibrary\Arduino.h"

#include "Hardware.h"
//#define FS_FILE_PREFIX "C:\\tmp"
//#define FS_SEPARATOR "\\"

/**
 * @brief Adafruit displayGlue static
 */

void setDisplayContrast() {}

int main()
{
    lv_init();

    LvGL_DisplayBase* lvglDisplay = displayInit();

    if (!lv_win32_init(
        GetModuleHandleW(NULL),
        SW_SHOW,
        lvglDisplay->width,
        lvglDisplay->height,
        LoadIconW(GetModuleHandleW(NULL), MAKEINTRESOURCE(IDI_LVGL))))
    {
        return -1;
    }
    
    Arduino_ButtonEncoder_LvGL_Input* lvglInput = encoderInit();
    //LvGLStatus result = displayGlue.begin((DISPLAY_TYPE*)NULL, (DisplayCallback)NULL, 128, 128, (INPUT_TYPE*)NULL, (InputCallback)NULL, LV_INDEV_TYPE_ENCODER, true);
    Arduino_LvGL_Glue displayGlue(g_display, lv_win32_encoder_device_object, true);

    //lv_win32_add_all_input_devices_to_group(NULL);
    //lv_win32_encoder_device_object

    lv_group_t* def_group = lv_group_create();
    if (def_group)
    {
        lv_group_set_default(def_group);
    }

    /*
     * Demos, benchmarks, and tests.
     *
     * Uncomment any one (and only one) of the functions below to run that
     * item.
     */

    // ----------------------------------
    // my freetype application
    // ----------------------------------

    ///*Init freetype library
    // *Cache max 64 faces and 1 size*/
    //lv_freetype_init(64, 1, 0);

    ///*Create a font*/
    //static lv_ft_info_t info;
    //info.name = "./lvgl/src/extra/libs/freetype/arial.ttf";
    //info.weight = 36;
    //info.style = FT_FONT_STYLE_NORMAL;
    //lv_ft_font_init(&info);

    ///*Create style with the new font*/
    //static lv_style_t style;
    //lv_style_init(&style);
    //lv_style_set_text_font(&style, info.font);

    ///*Create a label with the new style*/
    //lv_obj_t* label = lv_label_create(lv_scr_act());
    //lv_obj_add_style(label, &style, 0);
    //lv_label_set_text(label, "FreeType Arial Test");

    // ----------------------------------
    // my Win32 filesystem driver application
    // ----------------------------------

    /*::lv_fs_win32_init();

    lv_fs_dir_t d;
    if (lv_fs_dir_open(&d, "/") == LV_FS_RES_OK)
    {
        char b[MAX_PATH];
        memset(b, 0, MAX_PATH);
        while (lv_fs_dir_read(&d, b) == LV_FS_RES_OK)
        {
            printf("%s\n", b);
        }

        lv_fs_dir_close(&d);
    }*/

    // ----------------------------------
    // Set up the font and default theme
    // ----------------------------------

    lv_disp_t* display = displayGlue.getLvDisplay();

    static lv_font_t myAdaFont = {};
    adafruitToLvGLFont(&PixelOperator8pt7b, &myAdaFont, &lv_font_symbols_8);
    //lv_theme_t* binary_theme = lv_theme_binary_init(displayGlue.getLvDisplay(), true, &myAdaFont);
    //lv_disp_set_theme(display, binary_theme);
    //lv_group_t* group = lv_group_get_default();
    //lv_group_set_wrap(group, false);

    // initialise the binary theme
    lv_theme_t* theme = themeInit(displayGlue.getLvDisplay());
    lv_disp_set_theme(display, theme);

    // ----------------------------------
    // Demos from lv_examples
    // ----------------------------------

    
     //setup_sh110x(&myAdaFont);

    lv_obj_t* screen_obj = lv_scr_act();

    BluetoothScanner *bluetoothScanner = new BluetoothScanner();
    BluetoothBike* bluetoothBike = new BluetoothBike();
    BluetoothHeartRateMonitor* bluetoothHeartRateMonitor = new BluetoothHeartRateMonitor();
    BluetoothController* bluetoothController = new BluetoothController(bluetoothBike, bluetoothHeartRateMonitor, bluetoothScanner, BLE_CONNECTION_REQUIRES_SCAN_STOP);
    ConfigStore* configStore = new ConfigStore(FS_FILE_PREFIX FS_SEPARATOR "knownDevices.bin", FS_FILE_PREFIX FS_SEPARATOR "bikeConfig.bin", FS_FILE_PREFIX FS_SEPARATOR "displayConfig.bin", FS_FILE_PREFIX FS_SEPARATOR "saves");

    /*
    ScrollMenu scrollMenu(lv_win32_encoder_device_object);
    ButtonLabel buttonLabel(lv_win32_encoder_device_object);
    ScrollMenuItem connectMenuItem(&pressbutton);
    ScrollMenuItem settingsMenuItem(&spanner);
    scrollMenu.addMenuItem(&connectMenuItem);
    scrollMenu.addMenuItem(&settingsMenuItem);
    
    BluetoothScanList bluetoothScanList(reinterpret_cast<BluetoothMaster*>(&testbluetoothMaster), lv_win32_encoder_device_object);
    bluetoothScanList.setButtonLabel(&buttonLabel);
    scrollMenu.addMenuItem(&connectMenuItem);
    settingsMenuItem.setPopupItem(&bluetoothScanList);

    scrollMenu.setButtonLabel(&buttonLabel);

    scrollMenu.createLvObj(screen_obj);
    scrollMenu.focusLvObj();


    */
    LV_LOG_USER("Starting ------------------------------------------------------------------------");
    static FileSystem fileSystem;
    configStore->init(&fileSystem);
    if (configStore->readBTAddressMap() && configStore->readBikeConfig() && configStore->readDisplayConfig() && configStore->savesConfig()) {
    }
    else {
        LV_LOG_ERROR("Error reading config files, initialise default config.");
        configStore->writeDefaults();
    }


    lv_indev_t* indev = displayGlue.getLvInputDevice();

    lvgl_setup(configStore, bluetoothController, bluetoothBike, bluetoothHeartRateMonitor, bluetoothScanner, displayGlue, indev);

    // 
    //lv_indev_set_group(lv_win32_encoder_device_object, group_device);

    /*lv_obj_t* scan_label = lv_label_create(screen_obj);
    lv_label_set_text(scan_label, "iwejriwjrierij asd asd asda sadas sdasa reijreijrijjer");
    lv_label_set_long_mode(scan_label, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_size(scan_label, 64 - 20, BLUETOOTH_SCAN_LIST_LABEL_HEIGHT);
    lv_obj_align(scan_label, LV_ALIGN_TOP_MID, 0, 0);*/


    //lvgl_setup(display);
    //labelBottomBarUpDown();
    
    // lv_bin_demo_widgets();           // ok
    // lv_demo_benchmark();
    // lv_demo_keypad_encoder();    // ok
    // lv_demo_music();             // removed from repository
    // lv_demo_printer();           // removed from repository
    // lv_demo_stress();            // ok

    // ----------------------------------
    // LVGL examples
    // ----------------------------------

    /*
     * There are many examples of individual widgets found under the
     * lvgl\exampless directory.  Here are a few sample test functions.
     * Look in that directory to find all the rest.
     */

    // lv_ex_get_started_1();
    // lv_ex_get_started_2();
    // lv_ex_get_started_3();

    //lv_example_flex_1();
    // lv_example_flex_2();
    // lv_example_flex_3();
    // lv_example_flex_4();
    // lv_example_flex_5();
    // lv_example_flex_6();        // ok

    // lv_example_grid_1();
    // lv_example_grid_2();
    // lv_example_grid_3();
    // lv_example_grid_4();
    // lv_example_grid_5();
    // lv_example_grid_6();

    // lv_port_disp_template();
    // lv_port_fs_template();
    // lv_port_indev_template();

    // lv_example_scroll_1();
    // lv_example_scroll_2();
    // lv_example_scroll_3();

    // lv_example_style_1();
    // lv_example_style_2();
    // lv_example_style_3();
    // lv_example_style_4();        // ok
    // lv_example_style_6();        // file has no source code
    // lv_example_style_7();
    // lv_example_style_8();
    // lv_example_style_9();
    // lv_example_style_10();
    // lv_example_style_11();       // ok

    // ----------------------------------
    // LVGL widgets examples
    // ----------------------------------
     
    // lv_example_arc_1();
    // lv_example_arc_2();

    // lv_example_bar_1();          // ok
    // lv_example_bar_2();
    // lv_example_bar_3();
    // lv_example_bar_4();
    // lv_example_bar_5();
    // lv_example_bar_6();          // issues

    // lv_example_btn_1();
    // lv_example_btn_2();
    // lv_example_btn_3();

    // lv_example_btnmatrix_1();
    // lv_example_btnmatrix_2();
    // lv_example_btnmatrix_3();

    //lv_example_calendar_1();

    // lv_example_canvas_1();
    // lv_example_canvas_2();

    // lv_example_chart_1();        // ok
    // lv_example_chart_2();        // ok
    // lv_example_chart_3();        // ok
    // lv_example_chart_4();        // ok
    // lv_example_chart_5();        // ok
    // lv_example_chart_6();        // ok

    // lv_example_checkbox_1(&myAdaFont);

    // lv_example_colorwheel_1();   // ok

    // lv_example_dropdown_1();
    // lv_example_dropdown_2();
    // lv_example_dropdown_3();

    // lv_example_img_1();
    // lv_example_img_2();
    // lv_example_img_3();
    // lv_example_img_4();         // ok

    //lv_example_imgbtn_1();

    // lv_example_keyboard_1();    // ok

    // lv_example_label_1();
    // lv_example_label_2();       // ok

    // lv_example_led_1();

    // lv_example_line_1();

    // lv_example_list_1();

    // lv_example_meter_1();
    // lv_example_meter_2();
    // lv_example_meter_3();
    // lv_example_meter_4();       // ok

    // lv_example_msgbox_1();

    // lv_example_obj_1();         // ok

    // lv_example_roller_1();
    // lv_example_roller_2();      // ok

    // lv_example_slider_1();      // ok
    // lv_example_slider_2();      // issues
    // lv_example_slider_3();      // issues

    // lv_example_spinbox_1();

    // lv_example_spinner_1();     // ok

    // lv_example_switch_1();      // ok

    // lv_example_table_1();
    // lv_example_table_2();       // ok

   //  lv_example_tabview_1();

    //lv_example_textarea_1();    // ok
    // lv_example_textarea_2();
    // lv_example_textarea_3();    // ok, but not all button have functions

    // lv_example_tileview_1();    // ok

    // lv_example_win_1();         // ok


    // ----------------------------------
    // Task handler loop
    // ----------------------------------

    long frameCount = 0;

    BLEDevice test[36] = {
        BLEDevice("ff:12:22:33:12", "wibbel", "localname"),
        BLEDevice("fe:13:22:33:12", "wibbel", "`Athergg"),
        BLEDevice("aa:11:22:33:80", "wibbel", "LONG LABEL BT"),
        BLEDevice("ac:11:22:33:12", "", "we") };
    test[0]._testAddService(UUID_SPECIALIZED_READ_SERVICE_GEN1);
    test[0]._testAddService(UUID_CYCLE_SERVICE);
    test[1]._testAddService(UUID_SPECIALIZED_READ_SERVICE_GEN1);
    test[1]._testAddService(UUID_CYCLE_SERVICE);
    test[2]._testAddService(UUID_SPECIALIZED_READ_SERVICE_GEN1);
    test[2]._testAddService(UUID_CYCLE_SERVICE);
    test[3]._testAddService(UUID_SPECIALIZED_READ_SERVICE_GEN1);
    test[3]._testAddService(UUID_CYCLE_SERVICE);

    BikeState bikeState;
    bikeState.setAllMonitorAttributeType(MonitorAttributeType::CONSTANTLY);
    bikeState.setStateAttribute(BikeStateAttributeIndex::MOTOR_ASSIST_LEVEL, (uint16_t) 3, 0);
    bikeState.setStateAttribute(BikeStateAttributeIndex::RIDER_POWER, (uint16_t)75, 0);
    bikeState.setStateAttribute(BikeStateAttributeIndex::MOTOR_POWER, (uint16_t)990, 0);
    bikeState.setStateAttribute(BikeStateAttributeIndex::BATTERY_CHARGE_PERCENT, (uint8_t) 65, 0);
    NumberString bikeSerial = { 'W', 'B', 'X', '-', '1', '0', '1' };
    bikeState.setStateAttribute(BikeStateAttributeIndex::BIKE_SERIAL_NUMBER, bikeSerial, 0);
    bikeState.setStateAttribute(BikeStateAttributeIndex::WHEEL_CIRCUMFERENCE, (uint16_t)2000, 0);
    bikeState.setStateAttribute(BikeStateAttributeIndex::MOTOR_ODOMETER, (uint32_t)1500000, 0);
    ArduinoBLETester::setBikeState(bikeState);
    int testCount = 0;

    uint32_t wheelRotations = 0;
    uint16_t crankRotations = 0;
    uint8_t charge = 100;
    uint32_t prevMillis = millis();

    float speedDelta = 0.0;

    while (!lv_win32_quit_signal)
    {
        lv_task_handler();
        int waitSleep = (prevMillis + 20) - ((int)millis());
        if (waitSleep > 0) Sleep(waitSleep);
        prevMillis = millis();
        if (frameCount % 32 == 0)
        {
            wheelRotations+=1 + speedDelta;
            speedDelta += 0.01;
            crankRotations++;
            SpeedCadenceReading wheelRotationsReading{ wheelRotations, millis() };
            bikeState.setStateAttribute(BikeStateAttributeIndex::WHEEL_ROTATIONS, wheelRotationsReading, millis());
            SpeedCadenceReading crankRotationsReading{ crankRotations, millis() };
            bikeState.setStateAttribute(BikeStateAttributeIndex::CRANK_ROTATIONS, crankRotationsReading, millis());
            ArduinoBLETester::setBikeState(bikeState);
            ArduinoBLETester::cscMeasurementEvent(test[0], BLECharacteristic(UUID_CSC_MEASUREMENT_CHARACTERISTIC));

        }
        if (frameCount%10 == 0)
        {
            bikeState.setStateAttribute(BikeStateAttributeIndex::BATTERY_CHARGE_PERCENT, charge--, millis());
            if (charge == 0) charge = 100;
            ArduinoBLETester::setBikeState(bikeState);

            testCount = (testCount + 1) & 3;
            ArduinoBLETester::scanDiscoveresBLEDevice(&(test[testCount]));
        }
        if (frameCount % 30 == 0)
        {
            static uint16_t level = 0;
            bikeState.setStateAttribute(BikeStateAttributeIndex::MOTOR_ASSIST_LEVEL, (uint16_t)(level++ & 3), 0);
            ArduinoBLETester::setBikeState(bikeState);
        }
        frameCount++;

        bluetoothBike->checkForChange();
        bluetoothScanner->checkForChange();
    }

    return 0;
}
