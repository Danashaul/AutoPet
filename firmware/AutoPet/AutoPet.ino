#include "thingProperties.h"
#include "Adafruit_VL53L0X.h"

// Motor configuration
const int dirPin = 2;
const int stepPin = 3;

// Sensor configuration
Adafruit_VL53L0X lox = Adafruit_VL53L0X();
bool sensorActive = false;

// Timing and schedule state
unsigned long lastUpdate = 0;
bool feedOnlyOnce = false;

void setup() {
  Serial.begin(9600);
  delay(1500);
  pinMode(dirPin, OUTPUT);
  pinMode(stepPin, OUTPUT);
  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  Serial.println("Starting VL53L0X sensor...");
  if (!lox.begin()) {
    Serial.println("Warning: Failed to boot VL53L0X! Check wiring.");
    sensorActive = false;
  } else {
    Serial.println("Sensor is ready!");
    sensorActive = true;
  }
}

void loop() {
  ArduinoCloud.update();

  // Trigger once per observed active schedule window.
  if (feed_schedule.isActive()) {
    if (feedOnlyOnce == false) {
      Serial.println("⏰ TIMER ACTIVATED: Feeding now!");
      performFeeding();
      feedOnlyOnce = true;
    }
  } else {
    feedOnlyOnce = false;
  }

  // Update the food-level indication from the distance sensor.
  if (millis() - lastUpdate > 3000) {
    lastUpdate = millis();
    if (sensorActive) {
      VL53L0X_RangingMeasurementData_t measure;
      lox.rangingTest(&measure, false);
      if (measure.RangeStatus != 4) {
        int distance_mm = measure.RangeMilliMeter;
        int percentage = map(distance_mm, 200, 50, 0, 100);
        percentage = constrain(percentage, 0, 100);
        food_level = percentage;
        Serial.print("Distance: "); Serial.print(distance_mm); Serial.print(" mm | ");
        Serial.print("Food Level: "); Serial.print(percentage); Serial.println("%");
      }
    }
  }
}

// Activate the motor and record the command timestamp.
void performFeeding() {
  Serial.println("Starting Feed...");
  time_t rawtime = ArduinoCloud.getLocalTime();
  struct tm * ti = localtime(&rawtime);
  String hourStr = (ti->tm_hour < 10) ? "0" + String(ti->tm_hour) : String(ti->tm_hour);
  String minStr = (ti->tm_min < 10) ? "0" + String(ti->tm_min) : String(ti->tm_min);
  String dayStr = String(ti->tm_mday);
  String monthStr = String(ti->tm_mon + 1);
  String fullTimeStamp = dayStr + "/" + monthStr + "  " + hourStr + ":" + minStr;

  last_Fed = fullTimeStamp;
  status_light = true;
  ArduinoCloud.update();

  digitalWrite(dirPin, HIGH);
  for(int x = 0; x < 200; x++) {
    digitalWrite(stepPin, HIGH);
    delayMicroseconds(5000);
    digitalWrite(stepPin, LOW);
    delayMicroseconds(5000);
  }

  status_light = false;
  ArduinoCloud.update();
  Serial.print("Fed at: ");
  Serial.println(fullTimeStamp);
}

void onManualFeedChange() {
  if (manual_feed == true) {
    Serial.println("👆 Manual Button Pressed!");
    performFeeding();
    manual_feed = false;
  }
}

void onFeedScheduleChange() {
  // Intentionally empty.
}

void onMessageLogChange() {
  // Unused callback in this prototype.
}
