# ifndef SETTINGS_H
# define SETTINGS_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    MEASUREMENT_INTERVAL,
    SCREEN_BRIGHTNESS,
    USE_FAHRENHEIT,
    DISPLAY_PRESSURE
} SettingName;

typedef struct {
    uint16_t measurementInterval;
    uint8_t screenBrightness;
    bool useFahrenheit;
    bool displayPressure; //displays pressure Instead of Temp/Humidity
    } Settings;

typedef struct {
    char *settingTitle;
    SettingName setting;
    void *value;
} SettingCarrier;


int comparison(const void *a, const void *b);

void initializeSettings(Settings *settings);

void getSettings(const char *path, Settings *settings);
# endif
