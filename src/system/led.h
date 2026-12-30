#ifndef SLIMENRF_SYSTEM_LED
#define SLIMENRF_SYSTEM_LED

#include "zephyr/toolchain.h"

/*
LED priorities (0 is highest)
0: critical status
1: user interaction
2: boot/power
3: sensor
4: pair (esb)
5: error
6: charger
7: warn
8: system (persist)
*/

#define SYS_LED_PRIORITY_HIGHEST 0
#define SYS_LED_PRIORITY_CRITICAL 0
#define SYS_LED_PRIORITY_USER 1
#define SYS_LED_PRIORITY_BOOT 2
#define SYS_LED_PRIORITY_SENSOR 3
#define SYS_LED_PRIORITY_PAIR 4
#define SYS_LED_PRIORITY_ERROR 5
#define SYS_LED_PRIORITY_CHARGER 6
#define SYS_LED_PRIORITY_WARN 7
#define SYS_LED_PRIORITY_SYSTEM 8
#define SYS_LED_PATTERN_DEPTH 9

// RGB
// Red, Green, Blue

// Tri-color
// Red/Amber, Green, YellowGreen/White

// RG
// Red, Green

// Dual color
// Red/Amber, YellowGreen/White

// TODO: these patterns are kinda funky
enum sys_led_pattern {
	SYS_LED_PATTERN_OFF_FORCE, // ignores lower priority patterns

	SYS_LED_PATTERN_OFF, // yield to lower priority patterns
	SYS_LED_PATTERN_ON,																// Default | indicates busy
	SYS_LED_PATTERN_SHORT, // 100ms on 100ms off rapid flash								// Pairing | indicates waiting (pairing)
	SYS_LED_PATTERN_LONG, // rapid double-flash: 100ms on/off/on + 400ms off			// Default | waiting to settle (ZRO/6-side)
	SYS_LED_PATTERN_FLASH, // 200ms on 200ms off									// Default | indicates readiness

	SYS_LED_PATTERN_ONESHOT_WAKE, // 1.0s fade-in + 1.0s solid + 0.25s fade-out			// Success | wake from timeout
	SYS_LED_PATTERN_ONESHOT_POWERON, // 1.0s fade-in + 1.0s solid + 0.25s fade-out		// Success | wake from shutdown
	SYS_LED_PATTERN_ONESHOT_POWEROFF, // 0.25s solid bright + 1.0s smooth fade-out		// Shutdown

	SYS_LED_PATTERN_ONESHOT_PROGRESS, // 300ms off + 400ms on (no end bracket)			// Success | 6-side face captured
	SYS_LED_PATTERN_ONESHOT_COMPLETE, // 300ms off, 2x (400ms on, 200ms gap), 300ms off	// Success | calib/pair complete
	SYS_LED_PATTERN_ONESHOT_AUTOSLEEP_ON, // 300ms off, 3x (400ms on, 200ms gap), 300ms off	// Wake on Motion Mode
	SYS_LED_PATTERN_ONESHOT_NOSLEEP, // 300ms off, 4x (400ms on, 200ms gap), 300ms off	// NoSleep Mode
	SYS_LED_PATTERN_ONESHOT_CALIB_FAIL, // 300ms off, 2x 100ms rapid, 300ms off			// Error   | calibration failed
	SYS_LED_PATTERN_ONESHOT_PLUGGED, // 2 slow smooth breaths fading out, then OFF_FORCE while plugged in
	SYS_LED_PATTERN_ONESHOT_MAG_DETECT, // 60ms on, 60ms off, 60ms on (magnet detected flicker)

	SYS_LED_PATTERN_ON_PERSIST, // 20% duty cycle									// Success | indicates charged
	SYS_LED_PATTERN_LONG_PERSIST, // 20% duty cycle, 500ms on 500ms off				// Charging| indicates low battery
	SYS_LED_PATTERN_PULSE_PERSIST, // 5000ms pulsing								// Low battery (<30%)
	SYS_LED_PATTERN_ACTIVE_PERSIST, // 1000ms on, 13000ms off (14s beacon)			// Default | active & streaming

	SYS_LED_PATTERN_ERROR_A, // 5x 100ms rapid + 1000ms pause						// Error   | sensor/IMU error
	SYS_LED_PATTERN_ERROR_B, // 3x 100ms rapid + 1000ms pause						// Error   | receiver not found
	SYS_LED_PATTERN_ERROR_C, // 6x 100ms rapid + 1000ms pause						// Error   | system/hardware error
	SYS_LED_PATTERN_ERROR_D, // 500ms on 500ms off (same as SYS_LED_PATTERN_LONG)	// Error

	SYS_LED_PATTERN_WARNING, // 4x 100ms rapid + 1000ms pause						// Warning | thermal warning
	SYS_LED_PATTERN_CRITICAL, // 100ms on 100ms off									// Error   | critical charger fault
};

enum sys_led_color {
	SYS_LED_COLOR_DEFAULT,
	SYS_LED_COLOR_SUCCESS,
	SYS_LED_COLOR_ERROR,
	SYS_LED_COLOR_CHARGING,
	SYS_LED_COLOR_PAIRING,
};

// TODO: using packed attribute is maybe not super safe, could use distinct uint8_t type in structs instead and cast from enum
enum user_led_pattern {
	U_PATTERN_OFF = 0,
	U_PATTERN_ON = 1
} __packed;

void set_led(enum sys_led_pattern led_pattern, int priority);
void led_override(enum user_led_pattern pattern, uint8_t r, uint8_t g, uint8_t b, uint8_t brightness, uint32_t timeout);

#endif