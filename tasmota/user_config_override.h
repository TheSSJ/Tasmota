#ifndef _USER_CONFIG_OVERRIDE_H_
#define _USER_CONFIG_OVERRIDE_H_

// Custom features only for the main firmware
#ifndef FIRMWARE_SAFEBOOT

// ecotracker driver
#define USE_ECOTRACKER

// EasyMeter Q3A - SML
#undef USE_RULES
#define USE_SCRIPT
#define USE_SML_M

// OLED SSD1315
#define USE_I2C
#define USE_DISPLAY
#define USE_UNIVERSAL_DISPLAY

#endif  // FIRMWARE_SAFEBOOT

#endif  // _USER_CONFIG_OVERRIDE_H_
