void setup_wifi() {
  delay(10);
  // We start by connecting to a WiFi network
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* message, unsigned int length) {
  Serial.print("Message arrived on topic: ");
  Serial.print(topic);
  Serial.print(". Message: ");
  String messageTemp;

  for (unsigned int i = 0; i < length; i++) {
    Serial.print((char)message[i]);
    messageTemp += (char)message[i];
  }
  Serial.println();

  // If a message is received on the topic "Team3-LED", you check if the message is either "on" or "off".
  // Changes the output state according to the message
  if (String(topic) == "Team3-TIME") {
    //Serial.print("Time from IOT: ");
    messageTemp.trim();

    // Check that every character is a digit
    bool isNumber = messageTemp.length() > 0;
    for (unsigned int i = 0; i < messageTemp.length(); i++) {
      if (!isDigit(messageTemp[i])) {
        isNumber = false;
        break;
      }
      wifi_new = true;
    }

    if (isNumber) {
      wifitime = messageTemp.toInt();
      alarm_time = wifitime;
      //wifi_new = true;
      //Serial.println(wifitime);
    } else {
      messageTemp.toUpperCase();
      if (messageTemp == "STOP") {
        stop = true;
        Serial.println("STOP");
      } else {
        Serial.println("Error - NaN");
      }
    }
  }
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    // Attempt to connect
    if (client.connect(unique_identifier)) {
      Serial.println("connected");
      // Subscribe
      client.subscribe("Team3-TIME");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      // Wait 5 seconds before retrying
      delay(5000);
    }
  }
}