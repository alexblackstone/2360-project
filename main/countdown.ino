
void countdown(){
  //declare snooze_button;
  //doomsday scenario
  int count = 10;
  while(count>0){
    playSong();
    lcd.clear(); 
    lcd.setCursor(0, 0); // Reset cursor to (0,0)
    lcd.print("COUNT: ");
    lcd.print(count); //print count to lcd
    if(snooze_button){
      mp3->stop();
      return;
    }
    delay(1000);
    count--;//decrements count
  }
  dropTheEgg();
}