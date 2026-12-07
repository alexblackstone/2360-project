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

//---------------------BUTTON---------------------
const int snoozeButtonPin = 34;

//---------------------LED---------------------
const int ledPin = 36;

//---------------------LCD---------------------
LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display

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

//----------------STOP STGOP STOP STOP STOP
bool stop = false;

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
  
  //LCD SETUP
  lcd.init();// initialize the lcd 
  lcd.backlight(); // Turns on the LCD backlight.

  //LED SETUP
  // initialize LED for output
  pinMode(ledPin, OUTPUT);

  //start bt
  setupBLE();

  //setup speaker sd
  // Initialize the SD card. If it fails, print an error message.
  if (!SD_MMC.begin()) {
    Serial.println("SD card mount failed!");
  }

  //wifi setup
  // default settings
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);


  //BUTTON SETUP
  pinMode(snoozeButtonPin, INPUT);

}

void loop(){
  snooze_button = digitalRead(snoozeButtonPin);
  
  stop = false;
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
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
      //turn on LED to make notice of the play/pause button
      digitalWrite(ledPin, HIGH);
      delay(1000);
      digitalWrite(ledPin, LOW);
      //instruct user on how to set the time
      Serial.println("Use the IR Remote to enter the time for the alarm, in minutes. Please press the Play/Pause button when finished.");
      alarm_time = getTime();
      alarm_set = true;
    }
  }
  if(bluetoothTime() >=0){
    alarm_time = blue_time;
    alarm_set = false;
  }
  if(alarm_set){
     alarmSet(alarm_time);
     countdown();
     alarm_set = false;
  }
}

