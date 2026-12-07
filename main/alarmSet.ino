void alarmSet(int time){
  lcd.clear(); 
  lcd.setCursor(0, 0); // Reset cursor to (0,0)
  lcd.print("TIME (minutes): ");
  lcd.print(time)); //print count to lcd
  time = time * 60000; //minutes to milliseconds
  delay(time);
}