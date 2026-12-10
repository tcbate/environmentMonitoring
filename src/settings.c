#include <stdio.h>
#include <strings.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include "settings.h"

/**This function returns a pointer to the string
 * after skipping leading spaces. If there are no
 * leading spaces, the function returns the
 * original pointer.
 * @param char *string
 * @return pointer to the front trimmed string
 */
static char *trimFront(char *string) {
    while(*string != '\0'){
       if(isspace(*string)){
          string++;

       }else{
           break;
       }
    }
    return string; 
}

/**
 * This function removes spaces from the end of a string.
 * @param char *string
 * @return pointer to a string
 */
static char *trimEnd(char *string) {
    char *end = string + strlen(string);

    while (end > string && isspace((unsigned char)*(end - 1))) {
            end--;
        }
    *end = '\0';

    return string;
} 

static char *trim(char *string){
    string = trimFront(string);
    string = trimEnd(string);

    return string;
}

int comparison(const void *a,const void *b){
    const SettingCarrier *aSetting = a;
    const SettingCarrier *bSetting = b;
    

    return strcasecmp(aSetting->settingTitle, bSetting->settingTitle);
}

/**
 * For the moment, this will just print the settings
 * in the future, it will parse and return a struct
 */
void getSettings(const char *path, Settings *settings) {
    //initialize the settings carrier array for here
    size_t noSettings = 4;
    SettingCarrier settingsArray[noSettings];
    settingsArray[0].settingTitle = "measurementInterval";
    settingsArray[0].setting = MEASUREMENT_INTERVAL;
    settingsArray[0].value = &settings->measurementInterval;

    settingsArray[1].settingTitle= "screenBrightness";
    settingsArray[1].setting = SCREEN_BRIGHTNESS;
    settingsArray[1].value = &settings->screenBrightness;

    settingsArray[2].settingTitle = "useFahrenheit";
    settingsArray[2].setting = USE_FAHRENHEIT;
    settingsArray[2].value = &settings->useFahrenheit;

    settingsArray[3].settingTitle = "displayPressure";
    settingsArray[3].setting = DISPLAY_PRESSURE;
    settingsArray[3].value = &settings->displayPressure;
    
    qsort (settingsArray, noSettings, sizeof(SettingCarrier), comparison);

    char buffer[4096];
    char *cursor;
    char *frontCursor;
    char *value;
    char *parameter;

    SettingCarrier carrier; //declare a carrier for the loop;
    FILE *settingsFile = fopen(path, "r");
    if(!settingsFile){
        perror("Settings loading failed");
        return;
        //return null; //for later when this returns the settings struct
    }
    
    while(fgets(buffer, sizeof(buffer), settingsFile)) {
        cursor = buffer;
        parameter = buffer;
        value = buffer;
        //throw out comments
        strsep(&cursor,"#");

        //strip spaces
        strsep(&value, "=");
        if(value != NULL){
            parameter = trim(parameter);
            value = trim(value);
            carrier.settingTitle = parameter;

            SettingCarrier *foundSetting = bsearch(&carrier, 
                    settingsArray,
                    noSettings,
                    sizeof(SettingCarrier),
                    comparison);

            if(foundSetting != NULL){
                switch(foundSetting->setting){
                    case MEASUREMENT_INTERVAL:{
                        char *end;
                        errno = 0;
                        long number = strtol(value, &end, 10);

                        if(errno == 0 && *end == '\0' && end != value){
                            if(number > 0 && number <= UINT16_MAX){
                                *(uint16_t *)foundSetting->value = (uint16_t)number;
                            }
                        } else {
                            fprintf(stderr, 
                                "Invalid setting for Measurement Interval");
                        }
                        break;
                    }
                    case SCREEN_BRIGHTNESS:{
                        char *end;
                        errno = 0;
                        long number = strtol(value, &end, 10);

                        if(errno == 0 && *end == '\0' && end != value){
                            if(number >= 0 && number < 16){
                                *(uint8_t *)foundSetting->value = (uint8_t)number;
                            } else if(number >=16){
                                *(uint8_t *)foundSetting->value = (uint8_t)15;
                            } else {
                                *(uint8_t *)foundSetting->value = 0;
                            }
                        } else {
                            fprintf(stderr, "Invalid screen brightness");
                        }
                        break;
                    }
                                
                    case USE_FAHRENHEIT: 
                    case DISPLAY_PRESSURE: {
                        *(bool *)foundSetting->value = 
                            (strcasecmp(value, "true") == 0);
                        break;
                    }
                }
            }
            
            //printf("%s=%s\n", carrier->settingTitle,setting);
        }
    }

    fclose(settingsFile);
}

void initializeSettings(Settings *settings){
    settings->measurementInterval = 10;
    settings->screenBrightness = 15;
    settings->useFahrenheit = false;
    settings->displayPressure = false;
}
    
