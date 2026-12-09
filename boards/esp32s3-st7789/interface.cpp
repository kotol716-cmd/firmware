#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include <interface.h>

#define BTN_ACT LOW
#define BTN_PIN 0   // Кнопка OK / Выбор (встроенная BOOT)
#define UP_PIN  4   // Кнопка Вверх
#define DW_PIN  15  // Кнопка Вниз
#define ESC_PIN 6   // Кнопка Назад

/***************************************************************************************
** Function name: _setup_gpio()
***************************************************************************************/
void _setup_gpio() {
    pinMode(BTN_PIN, INPUT_PULLUP);
    pinMode(UP_PIN, INPUT_PULLUP);
    pinMode(DW_PIN, INPUT_PULLUP);
    pinMode(ESC_PIN, INPUT_PULLUP);

    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 40;
    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)9}; // sda, scl (Grove)
    bruceConfigPins.rfTx = 8;
    bruceConfigPins.rfRx = 9;
    bruceConfigPins.uart_bus = {(gpio_num_t)44, (gpio_num_t)43}; // rx, tx
    bruceConfigPins.gps_bus = {(gpio_num_t)44, (gpio_num_t)43};  // rx, tx
    bruceConfigPins.badusb_bus = {(gpio_num_t)9, (gpio_num_t)8}; // rx, tx
    bruceConfigPins.outer_bus = {(gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)10};
    bruceConfigPins.PN532_bus = {(gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)10};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)10, (gpio_num_t)9
    }; // sck,miso,mosi,cs,gdo0
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)14, (gpio_num_t)16
    }; // sck,miso,mosi,cs(ss),ce
    bruceConfigPins.SDCARD_bus = {(gpio_num_t)12, (gpio_num_t)13, (gpio_num_t)11, (gpio_num_t)17};

    bruceConfig.colorInverted = 1;
}

/***************************************************************************************
** Function name: _post_setup_gpio()
***************************************************************************************/
void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

/*********************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) {
    checkPowerSaveTime();

    if (digitalRead(BTN_PIN) == BTN_ACT) {
        if (!wakeUpScreen()) AnyKeyPress = true;
        SelPress = true;
        long tmp = millis();
        while ((millis() - tmp) < 200 && digitalRead(BTN_PIN) == BTN_ACT);
    }

    if (digitalRead(UP_PIN) == BTN_ACT) {
        if (!wakeUpScreen()) AnyKeyPress = true;
        PrevPress = true;
        long tmp = millis();
        while ((millis() - tmp) < 200 && digitalRead(UP_PIN) == BTN_ACT);
    }

    if (digitalRead(DW_PIN) == BTN_ACT) {
        if (!wakeUpScreen()) AnyKeyPress = true;
        NextPress = true;
        long tmp = millis();
        while ((millis() - tmp) < 200 && digitalRead(DW_PIN) == BTN_ACT);
    }

    if (digitalRead(ESC_PIN) == BTN_ACT) {
        if (!wakeUpScreen()) AnyKeyPress = true;
        EscPress = true;
        long tmp = millis();
        while ((millis() - tmp) < 200 && digitalRead(ESC_PIN) == BTN_ACT);
    }
}

void powerOff() { esp_deep_sleep_start(); }
void goToDeepSleep() { esp_deep_sleep_start(); }
void checkReboot() {}
