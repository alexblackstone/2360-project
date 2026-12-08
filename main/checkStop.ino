//check if stop stuff
bool checkStop(){
  if(stop){
    return true;
  } else{
    if (irrecv.decode(&results)) {
      String key = decodeKeyValue(results.value);
      irrecv.resume(); // Continue to receive the next signal
      if(key == "POWER"){
        return true;
      }
    }
  }
  return false;
}