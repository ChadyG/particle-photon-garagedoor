/* 
 * Project myProject
 * Author: Your Name
 * Date: 
 * For comprehensive documentation and examples, please visit:
 * https://docs.particle.io/firmware/best-practices/firmware-template/
 */

// Include Particle Device OS APIs
#include "Particle.h"

// Let Device OS manage the connection to the Particle Cloud
SYSTEM_MODE(AUTOMATIC);

// Run the application and system concurrently in separate threads
SYSTEM_THREAD(ENABLED);

// Show system, cloud connectivity, and application logs over USB
// View logs with CLI using 'particle serial monitor --follow'
SerialLogHandler logHandler(LOG_LEVEL_INFO);

// IO
int door = D0;
int doorVal = 0;
int publishedDoorVal = 2;

// LEDs
LEDStatus statusRed(RGB_COLOR_RED);
LEDStatus statusGreenBlink(RGB_COLOR_GREEN, LED_PATTERN_BLINK, LED_SPEED_FAST);
LEDStatus statusBlue(RGB_COLOR_BLUE);

// Cloud Values
int doorOpen() {
    return doorVal;
}

// setup() runs once, when the device is first turned on
void setup() {
    // Put initialization like pinMode and begin functions here
    pinMode(door, INPUT_PULLUP);    // sets pin as input
    Particle.variable("doorOpen", doorOpen);
}

// loop() runs over and over again, as quickly as it can execute.
void loop() {
    // Check value of D0 input and set LED and cloud value
    doorVal = digitalRead(door);
    if (doorVal) {
      // Door is open
      statusGreenBlink.setActive(true);
      statusBlue.setActive(false);
      Log.info("Setting door open");
    } else {
      // Door is closed
      statusGreenBlink.setActive(false);
      statusBlue.setActive(true);
      Log.info("Setting door closed");
    }
    
    // Only publish on change
    if (doorVal != publishedDoorVal) {
      if (doorVal) {
        Particle.publish("doorOpen");
        Particle.publish("doorState", "0");
        Log.info("Published door open");
      } else {
        Particle.publish("doorClose");
        Particle.publish("doorState", "1");
        Log.info("Published door closed");
      }
      publishedDoorVal = doorVal;
    }

    delay(1500);
}
