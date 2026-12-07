//SDA->21,SCL->22 
LiquidCrystal_I2C lcd(0x27,16,2);  // set the LCD address to 0x27 for a 16 chars and 2 line display
void countdown(){
  //declare snooze_button;
  //doomsday scenario
  lcd.init();// initialize the lcd 
  lcd.backlight(); // Turns on the LCD backlight.
  int count = 10;
  while(count>0){
    lcd.clear(); 
    lcd.setCursor(0, 0); // Reset cursor to (0,0)
    lcd.print("COUNT: ");
    lcd.print(count); //print count to lcd
    if(snooze_button){
      break;
    }
    delay(1000);
    count--;//decrements count
  }
  dropTheEgg();
}