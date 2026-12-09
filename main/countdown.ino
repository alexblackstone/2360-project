void countdown(){
  //declare snooze_button;
  if(checkStop()){
    stop = false;
    return;
  }
  //doomsday scenario
  playSong(true); // start the song once

  lcd.clear(); 
  lcd.setCursor(0, 0); // Reset cursor to (0,0)
  lcd.print("YOU HAVE 15");
  lcd.setCursor(0,1);
  lcd.print("SECONDS TO SNOOZE");

  if(mp3 && mp3->isRunning()){
    if(!mp3->loop()) mp3->stop();  // feeds the decoder; stops at end of file
  }
  lcd.clear();
  lcd.setCursor(0,0);
  
  int count = 5;
  while(count >=0){
    lcd.clear();
    lcd.print("COUNT: ");
    lcd.print(count);
    int time = millis();
    while(millis()-time<1000){
      snooze_button = digitalRead(snoozeButtonPin);
      if(snooze_button){
        lcd.clear();
        stop = false;
        return;
      }
    }
    count--;
  }
  dropTheEgg();
  playSong(false);
  if(mp3 && mp3->isRunning()){
    if(!mp3->loop()) mp3->stop();  // feeds the decoder; stops at end of file
  }
  lcd.clear();
}