
// Declare pointers for the MP3 generator, file source, and output.
AudioGeneratorMP3 *mp3;
AudioFileSourceFS *file;
AudioOutputI2S *out;

//10k resistor too quiet, 100o resistor has a buzz

const char* songs[] = {"/Rick.mp3", "/Mack.mp3", "/Sloopy.mp3"};

void playSong() {
  
  delay(1000);

  int rand = (int) random(2);
  // Open the MP3 file from the SD card.
  file = new AudioFileSourceFS(SD_MMC,songs[rand]);
  
  // Set up the I2S output on ESP32's internal DAC.
  out = new AudioOutputI2SNoDAC(25);
  out->SetGain(1.0);
  
  // Set the output to mono.
  out->SetOutputModeMono(true);

  // Initialize the MP3 generator with the file and output.
  mp3 = new AudioGeneratorMP3();
  mp3->begin(file, out);
}
