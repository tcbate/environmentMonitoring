#include <stdio.h>
#include "settings.h"

int main(void) {
        Settings settings;

        initializeSettings(&settings);
        getSettings("settings.conf", &settings);

        printf("Measurement Interval: %u seconds\n",
            (unsigned int)settings.measurementInterval);

        printf("Screen Brightness: %u\n",
            (unsigned int)settings.screenBrightness);

        printf("Use Fahrenheit: %s\n",
            settings.useFahrenheit ? "true" : "false");

        printf("Display Pressure: %s\n",
            settings.displayPressure ? "true" : "false");

        return 0;
}
