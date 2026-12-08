void countdown(){
  //declare snooze_button;
  if(checkStop()){
    stop = false;
    return;
  }
  //doomsday scenario
  int count = 10;
  playSong(); // start the song once
  while(count>0){
    lcd.clear(); 
    lcd.setCursor(0, 0); // Reset cursor to (0,0)
    lcd.print("COUNT: ");
    lcd.print(count); //print count to lcd

    // wait one second, but keep the music playing and keep checking the buttons
    unsigned long t = millis();
    while(millis() - t < 1000){
      unsigned long a = millis();
      if(mp3 && mp3->isRunning()){
        if(!mp3->loop()) mp3->stop();  // feeds the decoder; stops at end of file
      } else {
        playSong();                    // song ended, start another
      }
      unsigned long b = millis();
      client.loop();
      unsigned long c = millis();
      snooze_button = digitalRead(snoozeButtonPin); // read the button live
      bool stopped = checkStop();
      unsigned long d = millis();

      if (d - a > 200) {
        Serial.printf("slow pass: audio %lu ms, mqtt %lu ms, stop-check %lu ms\n", b - a, c - b, d - c);
      }

      if(snooze_button || stopped){
        lcd.clear();
        stopSong();
        stop = false;
        return;
      }
    }
    count--;//decrements count
  }
  stopSong();
  dropTheEgg();
}