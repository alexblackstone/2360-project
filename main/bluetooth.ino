// Returns the time (in minutes) received over Bluetooth, or -1 if nothing new has arrived.
// This does not wait, so loop() keeps running.
int bluetoothTime(){
  if (!blue_new) {
    return -1;
  }
  blue_new = false;
  int t = blue_time;
  // Send a notification and print the received text
  Serial.print("Received message: ");
  Serial.println(t);
  pCharacteristic->setValue(String(t).c_str());
  pCharacteristic->notify();
  return t;
}

// Define the BLE server callbacks
class MyServerCallbacks : public NimBLEServerCallbacks {
  // Print the connection message when a client is connected
  void onConnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo) override {
    Serial.println("Connected");
  }
  // Print the disconnection message when a client is disconnected
  void onDisconnect(NimBLEServer *pServer, NimBLEConnInfo &connInfo, int reason) override {
    Serial.println("Disconnected");
    NimBLEDevice::startAdvertising();  // let the phone reconnect
  }
};

// Define the BLE characteristic callbacks
class MyCharacteristicCallbacks : public NimBLECharacteristicCallbacks {
  void onWrite(NimBLECharacteristic *pChar, NimBLEConnInfo &connInfo) override {
    String value = String(pChar->getValue().c_str());
    value.trim();

    if (value.length() == 0) return;

    // Check that every character is a digit
    bool isNumber = true;
    for (unsigned int i = 0; i < value.length(); i++) {
      if (!isDigit(value[i])) {
        isNumber = false;
        break;
      }
    }

    if (isNumber) {
      blue_time = value.toInt();
      blue_new = true;
    } else {
      value.toUpperCase();
      if (value == "STOP") {
        stop = true;
      }
    }
  }
};

// Initialize the Bluetooth BLE
void setupBLE() {
  NimBLEDevice::init(bleName);                        // Initialize the BLE device
  NimBLEServer *pServer = NimBLEDevice::createServer();  // Create the BLE server
  // Print the error message if the BLE server creation fails
  if (pServer == nullptr) {
    Serial.println("Error creating BLE server");
    return;
  }
  pServer->setCallbacks(new MyServerCallbacks());  // Set the BLE server callbacks

  // Create the BLE service
  NimBLEService *pService = pServer->createService(SERVICE_UUID);
  // Print the error message if the BLE service creation fails
  if (pService == nullptr) {
    Serial.println("Error creating BLE service");
    return;
  }
  // Create the BLE characteristic for sending notifications (NimBLE adds the descriptor itself)
  pCharacteristic = pService->createCharacteristic(CHARACTERISTIC_UUID_TX, NIMBLE_PROPERTY::NOTIFY);
  // Create the BLE characteristic for receiving data
  NimBLECharacteristic *pCharacteristicRX = pService->createCharacteristic(
    CHARACTERISTIC_UUID_RX, NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
  pCharacteristicRX->setCallbacks(new MyCharacteristicCallbacks());  // Set the BLE characteristic callbacks
  pService->start();                                                 // Start the BLE service
  NimBLEAdvertising *pAdvertising = NimBLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();                                             // Start advertising
  Serial.println("Waiting for a client connection...");              // Wait for a client connection
}