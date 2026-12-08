// Function to decode the value of the IR signal
//Provided from Lab 5.14
String decodeKeyValue(unsigned long result)
{
  switch(result){
    case 0xFF6897:
      return "0";
    case 0xFF30CF:
      return "1"; 
    case 0xFF18E7:
      return "2"; 
    case 0xFF7A85:
      return "3"; 
    case 0xFF10EF:
      return "4"; 
    case 0xFF38C7:
      return "5"; 
    case 0xFF5AA5:
      return "6"; 
    case 0xFF42BD:
      return "7"; 
    case 0xFF4AB5:
      return "8"; 
    case 0xFF52AD:
      return "9"; 
    case 0xFF906F:
      return "+"; 
    case 0xFFA857:
      return "-"; 
    case 0xFFE01F:
      return "EQ"; 
    case 0xFFB04F:
      return "U/SD";
    case 0xFF9867:
      return "CYCLE";         
    case 0xFF22DD:
      return "PLAY/PAUSE";   
    case 0xFF02FD:
      return "BACKWARD";   
    case 0xFFC23D:
      return "FORWARD";   
    case 0xFFA25D:
      return "POWER";   
    case 0xFFE21D:
      return "MUTE";   
    case 0xFF629D:
      return "MODE";       
    case 0xFFFFFFFF:
      return "ERROR";   
    default :
      return "ERROR";
  }
}


int getTime() {
  int timeValue = 0;
  while (true) {
    if (irrecv.decode(&results)) {
      String key = decodeKeyValue(results.value);
      irrecv.resume();  // ready for the next signal
      if (key.length() == 1 && isDigit(key[0])) {
        timeValue = timeValue * 10 + key.toInt();
        Serial.print(key);
        Serial.print(" ");
      } else if (key == "BACKWARD") {
        timeValue = timeValue / 10;
      } else if (key == "PLAY/PAUSE") {
        break;
      }
    }
    Serial.println(timeValue);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Current time: ");
    lcd.print(timeValue);
    lcd.setCursor(0,1);
    lcd.print("Minutes");
    client.loop();  // keep wifi open
    delay(10);
  }
  return timeValue;
}