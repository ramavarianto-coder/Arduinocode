/**********************************************************************************
KODE SKRIPSI
 **********************************************************************************/

#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
#include <ESP8266Wifi.h>

const char DEVICE_LOGIN_NAME[]  = "7eee9ef3-f7f9-4035-b0b6-b71a302d419c"; //DEVICE ID

const char SSID[]               = "rama416";    //WiFi SSID
const char PASS[]               = "kitsune1211";    //WiFi password
const char DEVICE_KEY[]         = "pxsDrmpNEuJOVMenagR6utgii";    //Secret Key


// define the GPIO connected with Relays and switches
#define RelayPin1 5  //D1
#define RelayPin2 4  //D2
#define RelayPin3 14 //D5
#define RelayPin4 12 //D6

#define SwitchPin1 D4  //D4
#define SwitchPin2 0   //D3 
#define SwitchPin3 13  //D7
#define SwitchPin4 3   //RX

#define wifiLed   16   //D0


int toggleState_1 = 0; //Define integer to remember the toggle state for relay 1
int toggleState_2 = 0; //Define integer to remember the toggle state for relay 2
int toggleState_3 = 0; //Define integer to remember the toggle state for relay 3
int toggleState_4 = 0; //Define integer to remember the toggle state for relay 4

void onSwitch1Change();
void onSwitch2Change();
void onSwitch3Change();
void onSwitch4Change();

CloudSwitch switch1;
CloudSwitch switch2;
CloudSwitch switch3;
CloudSwitch switch4;

void initProperties(){

  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);

  ArduinoCloud.addProperty(switch1, READWRITE, ON_CHANGE, onSwitch1Change);
  ArduinoCloud.addProperty(switch2, READWRITE, ON_CHANGE, onSwitch2Change);
  ArduinoCloud.addProperty(switch3, READWRITE, ON_CHANGE, onSwitch3Change);
  ArduinoCloud.addProperty(switch4, READWRITE, ON_CHANGE, onSwitch4Change);

}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);

const int debounceDelay = 200; // Debounce delay in milliseconds
unsigned long lastDebounceTime1 = 0;
unsigned long lastDebounceTime2 = 0;
unsigned long lastDebounceTime3 = 0;
unsigned long lastDebounceTime4 = 0;

// Variabel untuk mengukur response time
unsigned long pressTime1 = 0;
unsigned long responseTime1 = 0;
unsigned long pressTime2 = 0;
unsigned long responseTime2 = 0;
unsigned long pressTime3 = 0;
unsigned long responseTime3 = 0;
unsigned long pressTime4 = 0;
unsigned long responseTime4 = 0;

// Track the previous state of each switch to handle edge detection
bool previousSwitchState1 = HIGH;
bool previousSwitchState2 = HIGH;
bool previousSwitchState3 = HIGH;
bool previousSwitchState4 = HIGH;

void manual_control() {
  unsigned long currentMillis = millis();

  // Manual Switch Control
  // Check each switch pin and toggle the corresponding relay if the switch is pressed (LOW state)
  
  // Check if Switch 1 is pressed
  if (digitalRead(SwitchPin1) == LOW && previousSwitchState1 == HIGH) {

    // Waktu saat tombol mulai ditekan
    pressTime1 = micros();      // micros

    if (currentMillis - lastDebounceTime1 >= debounceDelay) {

        toggleState_1 = !toggleState_1;

        digitalWrite(RelayPin1, !toggleState_1);

        // Hitung waktu dari tombol ditekan sampai relay diperintah berubah
        responseTime1 = micros() - pressTime1;

        Serial.print("Relay1 Response Time = ");
        Serial.print(responseTime1);
        Serial.println(" us");

        switch1 = toggleState_1;

        lastDebounceTime1 = currentMillis;
    }
}

previousSwitchState1 = digitalRead(SwitchPin1);

  // Check if Switch 2 is pressed
  if (digitalRead(SwitchPin2) == LOW && previousSwitchState2 == HIGH) {

    if (currentMillis - lastDebounceTime2 >= debounceDelay) {

      pressTime2 = micros();

      toggleState_2 = !toggleState_2;

      digitalWrite(RelayPin2, !toggleState_2);

      responseTime2 = micros() - pressTime2;

      Serial.print("Relay2 Response Time = ");
      Serial.print(responseTime2);
      Serial.println(" us");

      switch2 = toggleState_2;

      lastDebounceTime2 = currentMillis;
    }
}

previousSwitchState2 = digitalRead(SwitchPin2);

  // Check if Switch 3 is pressed
  if (digitalRead(SwitchPin3) == LOW && previousSwitchState3 == HIGH) {

    if (currentMillis - lastDebounceTime3 >= debounceDelay) {

      pressTime3 = micros();

      toggleState_3 = !toggleState_3;

      digitalWrite(RelayPin3, !toggleState_3);

      responseTime3 = micros() - pressTime3;

      Serial.print("Relay3 Response Time = ");
      Serial.print(responseTime3);
      Serial.println(" us");

      switch3 = toggleState_3;

      lastDebounceTime3 = currentMillis;
    }
}

previousSwitchState3 = digitalRead(SwitchPin3);

  // Check if Switch 4 is pressed
  if (digitalRead(SwitchPin4) == LOW && previousSwitchState4 == HIGH) {

    if (currentMillis - lastDebounceTime4 >= debounceDelay) {

      pressTime4 = micros();

      toggleState_4 = !toggleState_4;

      digitalWrite(RelayPin4, !toggleState_4);

      responseTime4 = micros() - pressTime4;

      Serial.print("Relay4 Response Time = ");
      Serial.print(responseTime4);
      Serial.println(" us");

      switch4 = toggleState_4;

      lastDebounceTime4 = currentMillis;
    }
}

previousSwitchState4 = digitalRead(SwitchPin4);
}

void setup() {
  // Initialize serial and wait for port to open:
  Serial.begin(115200);
  // This delay gives the chance to wait for a Serial Monitor without blocking if none is found
  delay(1500);

  // Defined in thingProperties.h
  initProperties();

  // Connect to Arduino IoT Cloud
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  pinMode(RelayPin1, OUTPUT);
  pinMode(RelayPin2, OUTPUT);
  pinMode(RelayPin3, OUTPUT);
  pinMode(RelayPin4, OUTPUT);

  pinMode(wifiLed, OUTPUT);

  pinMode(SwitchPin1, INPUT_PULLUP);
  pinMode(SwitchPin2, INPUT_PULLUP);
  pinMode(SwitchPin3, INPUT_PULLUP);
  pinMode(SwitchPin4, INPUT_PULLUP);

  //During Starting all Relays should TURN OFF
  digitalWrite(RelayPin1, HIGH);
  digitalWrite(RelayPin2, HIGH);
  digitalWrite(RelayPin3, HIGH);
  digitalWrite(RelayPin4, HIGH);

  digitalWrite(wifiLed, HIGH);  //Turn OFF WiFi LED
}

void loop() {
  ArduinoCloud.update();
  
  manual_control(); //Control relays manually

  if (WiFi.status() != WL_CONNECTED)
  {
    digitalWrite(wifiLed, HIGH); //Turn OFF WiFi LED
    //Serial.println("NO WIFI");
  }
  else{
    digitalWrite(wifiLed, LOW); //Turn ON WiFi LED
    //Serial.println("YES WIFI");
  }
}

void onSwitch1Change() {

  unsigned long cloudTime = micros();

  if (switch1 == 1)
  {
    digitalWrite(RelayPin1, LOW);

    toggleState_1 = 1;

    Serial.print("Cloud Relay1 ON response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
  else
  {
    digitalWrite(RelayPin1, HIGH);

    toggleState_1 = 0;

    Serial.print("Cloud Relay1 OFF response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
}

void onSwitch2Change() {

  unsigned long cloudTime = micros();

  if (switch2 == 1)
  {
    digitalWrite(RelayPin2, LOW);

    toggleState_2 = 1;

    Serial.print("Cloud Relay2 ON response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
  else
  {
    digitalWrite(RelayPin2, HIGH);

    toggleState_2 = 0;

    Serial.print("Cloud Relay2 OFF response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
}

void onSwitch3Change() {

  unsigned long cloudTime = micros();

  if (switch3 == 1)
  {
    digitalWrite(RelayPin3, LOW);

    toggleState_3 = 1;

    Serial.print("Cloud Relay3 ON response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
  else
  {
    digitalWrite(RelayPin3, HIGH);

    toggleState_3 = 0;

    Serial.print("Cloud Relay3 OFF response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
}

void onSwitch4Change() {

  unsigned long cloudTime = micros();

  if (switch4 == 1)
  {
    digitalWrite(RelayPin4, LOW);

    toggleState_4 = 1;

    Serial.print("Cloud Relay4 ON response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
  else
  {
    digitalWrite(RelayPin4, HIGH);

    toggleState_4 = 0;

    Serial.print("Cloud Relay4 OFF response = ");
    Serial.print(micros() - cloudTime);
    Serial.println(" us");
  }
}

