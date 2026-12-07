#include "AudioFileSourceFS.h"
#include "AudioOutputI2SNoDAC.h"
#include "AudioGeneratorMP3.h"
#include "SD_MMC.h"
#include "FS.h"
#include <IRremoteESP8266.h>
#include <IRrecv.h>
#include <ESP32Servo.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
//---------------------ALARM---------------------
//time for the alarm
int alarm_time;

//boolean to see if alarm has been set
bool alarm_set = false;

//---------------------SERVO---------------------
// Servo and pin used
Servo myServo;
const int servoPin = 25;

// Define the minimum and maximum pulse widths for the servo
const int minPulseWidth = 500; // 0.5 ms
const int maxPulseWidth = 2500; // 2.5 ms

//---------------------IR---------------------
// Define the IR receiver pin
const uint16_t IR_RECEIVE_PIN = 14;

// Create an IRrecv object
IRrecv irrecv(IR_RECEIVE_PIN);

// Create a decode_results object
decode_results results;


void setup(){
  // Start serial communication
  Serial.begin(115200);

  // Start the IR receiver
  irrecv.enableIRIn();

  //SERVO SETUP
  //start the servo motor
  // Attach the servo
  myServo.attach(servoPin, minPulseWidth, maxPulseWidth);

  // Set the PWM frequency for the servo
  myServo.setPeriodHertz(50); // Standard 50Hz servo
}

void loop(){
  // If an IR signal is received
  if (irrecv.decode(&results)) {
    String key = decodeKeyValue(results.value);
    if (key != "ERROR") {
      // Print the value of the signal to the serial monitor
      Serial.println(key);
    }
    irrecv.resume(); // Continue to receive the next signal
    Serial.println("Press the Play/Pause button to set up the alarm");
    if(key == "PLAY/PAUSE"){
      Serial.println("Use the IR Remote to enter the time for the alarm, in minutes: ");
      alarm_time = getTime();
      alarm_set = true;
    }
  }
  if(alarm_set){
     alarmSet(alarm_time);
     countdown();
  }
}

