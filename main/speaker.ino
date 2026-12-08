//10k resistor too quiet, 100o resistor has a buzz

const char* songs[] = {"/RickIntro.mp3", "RickRest.mp3"};

// Stop playback. The decoder and output are kept; only the file source is freed.
void stopSong() {
  if (mp3 && mp3->isRunning()) mp3->stop();
  if (file) { 
    delete file; 
    file = nullptr; 
    }
}

bool playSong(bool intro) {
  if (!sdOK || !mp3 || !out) return false;
  stopSong(); // clean up any previous song first

  int pick = 1;
  if(intro){
    pick = 0;
  }
  // Open the MP3 file from the SD card.
  file = new AudioFileSourceFS(SD_MMC, songs[pick]);

  // Initialize the MP3 generator with the file and output.
  bool ok = mp3->begin(file, out);
  if (!ok) {
    Serial.print("Could not play ");
    Serial.println(songs[pick]);
    stopSong();
  }
  return ok;
}