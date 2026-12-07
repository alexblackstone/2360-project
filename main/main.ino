#include "AudioFileSourceFS.h"
#include "AudioOutputI2SNoDAC.h"
#include "AudioGeneratorMP3.h"
#include "SD_MMC.h"
#include "FS.h"
#include <IRremoteESP8266.h>
#include <IRrecv.h>
//time for the alarm
int alarm_time;

//boolean to see if alarm has been set
bool alarm_set = false;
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

