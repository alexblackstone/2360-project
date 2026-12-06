// Replace the next variables with your SSID/Password combination
const char* ssid = "Registered4OSU";
const char* password = "Vr6TUMcxT7HbWNMf";

// Add your MQTT Broker address, example:
const char* mqtt_server = "broker.hivemq.com";
const char* unique_identifier = "Team3-esp32";

WiFiClient espClient;
PubSubClient client(espClient);
long lastMsg = 0;
int value = 0;
int wifitime;

void setup() {
  Serial.begin(115200);
  delay(2000);
  // default settings
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  pinMode(buttonPin, INPUT);
}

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

  for (int i = 0; i < length; i++) {
    Serial.print((char)message[i]);
    messageTemp += (char)message[i];
  }
  Serial.println();

  // If a message is received on the topic "Team3-LED", you check if the message is either "on" or "off".
  // Changes the output state according to the message
  if (String(topic) == "Team3-TIME") {
    Serial.print("Time from IOT: ");
    if (strtol(messageTemp)) {
      wifitime = messageTemp.toInt();
      Serial.println(wifitime);
    } else{
      Serial.println("Error - NaN");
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


//add to normal loop
void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();
}