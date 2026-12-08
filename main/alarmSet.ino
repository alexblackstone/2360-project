// Waits for the alarm time. Returns true if the wait finished,
// or false if it was stopped (STOP from bluetooth/wifi or the POWER button from ir)
bool alarmSet(int minutes){
  //minutes to milliseconds
  int endTime = millis() + minutes * 60000;
  int lastShown = -1;  // last number of seconds drawn, so we only change lcd when it changes

  lcd.clear();
  lcd.setCursor(0, 0); // reset cursor to (0,0)
  lcd.print("TIME LEFT:");

  while((millis() - endTime) < 0){
    int secsLeft = (endTime - millis()) / 1000;
    if(secsLeft != lastShown){
      lastShown = secsLeft;
      lcd.setCursor(0, 1);
      int hours = minutes/60;
      int mins = minutes - (hours*60);
      int sec = 60*(minutes - (hours*60) - mins);
      lcd.print(hours);
      lcd.print(":");
      lcd.print(mins);
      lcd.print(":"); //maybe make flash if you have time
      lcd.print(sec);
    }
    client.loop(); //check wifi
    if(checkStop()){
      return false;
    }
    delay(10);
  }
  return true;
}