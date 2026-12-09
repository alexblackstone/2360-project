// Waits for the alarm time. Returns true if the wait finished,
// or false if it was stopped (STOP from bluetooth/wifi or the POWER button from ir)
bool alarmSet(int minutes){
  //minutes to milliseconds
  int endTime = (int)millis() + (minutes * 60000);
  int lastShown = -1;  // last number of seconds drawn, so we only change lcd when it changes

  lcd.clear();
  lcd.setCursor(0, 0); // reset cursor to (0,0)
  lcd.print("TIME LEFT:");

  while(((int)millis() - endTime) < 0){
    int secsLeft = (endTime - (int)millis()) / 1000;
    if(secsLeft != lastShown){
      lastShown = secsLeft;
      lcd.setCursor(0, 1);
      int hours = secsLeft/3600;
      int mins = secsLeft/60 - (hours*3600);
      int sec = secsLeft - (hours*3600) - (mins*60);
      char minBuf[3];
      char secBuf[3];
      snprintf(minBuf,3,"%02d",mins);
      snprintf(secBuf,3,"%02d",sec);
      lcd.print(hours);
      lcd.print(":");
      lcd.print(minBuf);
      lcd.print(":"); //maybe make flash if you have time
      lcd.print(secBuf);
    }
    client.loop(); //check wifi
    if(checkStop()){
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("ALARM CANCELLED");
      delay(2000); //just tell them for two seconds then move on
      lcd.clear();
      return false;
    }
    delay(10);
  }
  return true;
}