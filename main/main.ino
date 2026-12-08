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
#include <NimBLEDevice.h> //had to use nimble because built in ble was taking too much memory
#include <WiFi.h>
#include <PubSubClient.h>

//speaker

// Declare pointers for the MP3 generator, file source, and output.
AudioGeneratorMP3 *mp3 = nullptr;
AudioFileSourceFS *file = nullptr;
AudioOutputI2S *out = nullptr;
bool sdOK = false;


//-------------------blue--------------
// blue_time is set by the BLE callback; blue_new says a new value is waiting
volatile int blue_time = -1;
volatile bool blue_new = false;

// Define the Bluetooth device name
const char *bleName = "ESP32_Bluetooth";

// Define the UUIDs of the service and characteristics
#define SERVICE_UUID "8785d8b3-9d23-473b-aee5-3fabe2ba9583"
#define CHARACTERISTIC_UUID_RX "b2bcd13b-aab6-4660-92ae-40abf6941fce"
#define CHARACTERISTIC_UUID_TX "4219d86a-d701-4fd2-bd84-04db50f70fe2"

// Define the Bluetooth characteristic
BLECharacteristic *pCharacteristic;




//---------wifi---------------
// Replace the next variables with your SSID/Password combination
const char* ssid = "Registered4OSU";
const char* password = "Vr6TUMcxT7HbWNMf";

// Add your MQTT Broker address, example:
const char* mqtt_server = "broker.hivemq.com";
const char* unique_identifier = "Team3-esp32";

WiFiClient espClient;
PubSubClient client(espClient);
long lastMsg = 0;
int value = 0;
int wifitime;
bool wifi_new = false; // true when a new time arrived over MQTT

//---------------------BUTTON---------------------
const int snoozeButtonPin = 34;
bool snooze_button = false;

//---------------------LED---------------------
const int ledPin = 32;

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
const int servoPin = 26;

// Define the minimum and maximum pulse widths for the servo
const int minPulseWidth = 500; // 0.5 ms
const int maxPulseWidth = 2500; // 2.5 ms

//---------------------IR---------------------
// Define the IR receiver pin
const uint16_t IR_RECEIVE_PIN = 27;

// Create an IRrecv object
IRrecv irrecv(IR_RECEIVE_PIN);

// Create a decode_results object
decode_results results;

//----------------STOP STGOP STOP STOP STOP
volatile bool stop = false;

void setup(){
  // Start serial communication
  Serial.begin(115200);
  delay(2000);

  //songs
  // Create the MP3 decoder and audio output FIRST, while there is plenty of free memory.
  // They are reused for every song (never deleted).
  mp3 = new AudioGeneratorMP3();
  out = new AudioOutputI2SNoDAC();
  out->SetPinout(33, 18, 25);
  out->SetGain(1.0);
  out->SetOutputModeMono(true);
  Serial.print("heap after audio alloc: ");
  Serial.println(ESP.getFreeHeap());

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
  // Initialize the SD card. If it fails, print an error message
  sdOK = SD_MMC.begin(); 
  if (!sdOK) {
    Serial.println("SD card mount failed!");
  }

  //wifi setup
  // default settings
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  //BUTTON SETUP
  pinMode(snoozeButtonPin, INPUT);

  Serial.println("Press the Play/Pause button to set up the alarm");
  Serial.println("Or send time to bluetooth/Wifi");
}

void loop(){
  snooze_button = digitalRead(snoozeButtonPin);
  static unsigned long lastBeat = 0;
  if (millis() - lastBeat > 2000) {
    lastBeat = millis();
    Serial.print("loop alive, free heap: ");
    Serial.print(ESP.getFreeHeap());
    Serial.print(", largest block: ");
    Serial.println(ESP.getMaxAllocHeap());
  }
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
  // If a time arrived over Bluetooth (bluetoothTime returns -1 when nothing new)
  int bt = bluetoothTime();
  if(bt >= 0){
    alarm_time = bt;
    alarm_set = true;
  }
  // If a time arrived over MQTT
  if(wifi_new){
    wifi_new = false;
    alarm_time = wifitime;
    alarm_set = true;
  }
  if(alarm_set){
     alarm_set = false;
     Serial.print("STAGE 1: alarm set, minutes = ");
     Serial.println(alarm_time);
     // alarmSet returns false if the wait was stopped
     if(alarmSet(alarm_time)){
       Serial.println("STAGE 2: wait finished, starting countdown");
       countdown();
       Serial.println("STAGE 3: countdown finished");
     } else {
       Serial.println("Wait was stopped");
     }
     stop = false;
  }
}