// Waits for the alarm time. Returns true if the wait finished,
// or false if it was stopped (STOP from BLE/MQTT or the POWER button).
bool alarmSet(int minutes){
  //minutes to milliseconds
  unsigned long endTime = millis() + (unsigned long)minutes * 60000UL;
  long lastShown = -1;  // last number of seconds drawn, so we only redraw when it changes

  lcd.clear();
  lcd.setCursor(0, 0); // Reset cursor to (0,0)
  lcd.print("TIME LEFT:");

  while((long)(millis() - endTime) < 0){
    long secsLeft = (long)(endTime - millis()) / 1000;
    if(secsLeft != lastShown){
      lastShown = secsLeft;
      lcd.setCursor(0, 1);
      // print as MM:SS, padded so old digits get overwritten
      char buf[17];
      snprintf(buf, sizeof(buf), "%02ld:%02ld          ", secsLeft / 60, secsLeft % 60);
      lcd.print(buf);
    }
    client.loop();        // keep wifi alive during the wait
    if(checkStop()){
      return false;
    }
    delay(10);
  }
  return true;
}