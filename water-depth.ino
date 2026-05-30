/*
====================================================================
 SMART WATER DEPTH DETECTION SYSTEM
====================================================================

COMPONENTS

1. Arduino UNO
2. HC-SR04 Ultrasonic Sensor
3. HC-05 Bluetooth Module
4. Active Buzzer
5. Relay Module
6. Pump/Motor
7. Green LED
8. Yellow LED
9. Red LED
10. Water Tank

====================================================================
PIN CONNECTIONS
====================================================================

HC-SR04
VCC  -> 5V
GND  -> GND
TRIG -> D7
ECHO -> D6

BUZZER
+ -> D3
- -> GND

RELAY
IN -> D4
VCC -> 5V
GND -> GND

GREEN LED
+ -> D9 through 220Ω

YELLOW LED
+ -> D5 through 220Ω

RED LED
+ -> D8 through 220Ω

HC05

TX -> D10
RX -> D11 (Voltage Divider Recommended)

====================================================================
*/

#include <NewPing.h>
#include <SoftwareSerial.h>
#include <EEPROM.h>

// ======================================================
// PINS
// ======================================================

#define TRIG_PIN      7
#define ECHO_PIN      6

#define BUZZER_PIN    3

#define RELAY_PIN     4

#define GREEN_LED     9
#define YELLOW_LED    5
#define RED_LED       8

#define BT_RX         10
#define BT_TX         11

// ======================================================
// SETTINGS
// ======================================================

#define MAX_DISTANCE      200

float TANK_HEIGHT = 20.0;

float WARNING_LEVEL = 50.0;
float DANGER_LEVEL  = 80.0;

unsigned long BUZZER_DELAY = 5000;
unsigned long PUMP_TIMEOUT = 30000;

// ======================================================
// OBJECTS
// ======================================================

NewPing sonar(TRIG_PIN,ECHO_PIN,MAX_DISTANCE);

SoftwareSerial BT(BT_RX,BT_TX);

// ======================================================
// VARIABLES
// ======================================================

float distanceCM = 0;
float waterDepth = 0;
float levelPercent = 0;

bool alarmTriggered = false;
bool relayRunning = false;

unsigned long alarmStartTime = 0;
unsigned long relayStartTime = 0;

unsigned long previousSensorRead = 0;
unsigned long previousBluetoothSend = 0;
unsigned long previousSerialPrint = 0;

// ======================================================
// FILTERED SENSOR
// ======================================================

float getFilteredDistance()
{
  float total = 0;
  int validCount = 0;

  for(int i=0;i<15;i++)
  {
    float reading = sonar.ping_cm();

    if(reading > 0)
    {
      total += reading;
      validCount++;
    }

    delay(15);
  }

  if(validCount == 0)
  {
    return -1;
  }

  return total / validCount;
}

// ======================================================
// LED CONTROL
// ======================================================

void setGreen()
{
  digitalWrite(GREEN_LED,HIGH);
  digitalWrite(YELLOW_LED,LOW);
  digitalWrite(RED_LED,LOW);
}

void setYellow()
{
  digitalWrite(GREEN_LED,LOW);
  digitalWrite(YELLOW_LED,HIGH);
  digitalWrite(RED_LED,LOW);
}

void setRed()
{
  digitalWrite(GREEN_LED,LOW);
  digitalWrite(YELLOW_LED,LOW);
  digitalWrite(RED_LED,HIGH);
}

// ======================================================
// BLUETOOTH DATA
// ======================================================

void sendBluetoothData()
{
  BT.print("Depth=");
  BT.print(waterDepth,1);

  BT.print(",Level=");
  BT.print(levelPercent,1);

  BT.print(",Pump=");

  if(relayRunning)
    BT.print("ON");
  else
    BT.print("OFF");

  BT.print(",Threshold=");
  BT.println(DANGER_LEVEL);
}

// ======================================================
// SERIAL DASHBOARD
// ======================================================

void printDashboard()
{
  Serial.println();
  Serial.println("===================================");

  Serial.print("Distance      : ");
  Serial.print(distanceCM);
  Serial.println(" cm");

  Serial.print("Water Depth   : ");
  Serial.print(waterDepth);
  Serial.println(" cm");

  Serial.print("Tank Level    : ");
  Serial.print(levelPercent);
  Serial.println(" %");

  Serial.print("Pump Status   : ");

  if(relayRunning)
    Serial.println("ON");
  else
    Serial.println("OFF");

  Serial.print("Alarm Status  : ");

  if(alarmTriggered)
    Serial.println("ACTIVE");
  else
    Serial.println("NORMAL");

  Serial.println("===================================");
}

// ======================================================
// SENSOR ERROR
// ======================================================

void sensorError()
{
  noTone(BUZZER_PIN);

  digitalWrite(RELAY_PIN,LOW);

  digitalWrite(GREEN_LED,LOW);
  digitalWrite(YELLOW_LED,LOW);

  digitalWrite(RED_LED,HIGH);

  tone(BUZZER_PIN,1000,500);

  Serial.println("Sensor Error");

  BT.println("ERROR:SENSOR");
}

// ======================================================
// BLUETOOTH COMMANDS
// ======================================================

void readBluetoothCommands()
{
  if(BT.available())
  {
    String command = BT.readStringUntil('\n');

    command.trim();

    if(command.startsWith("TH="))
    {
      float newValue =
      command.substring(3).toFloat();

      if(newValue > 10 &&
         newValue <= 100)
      {
        DANGER_LEVEL = newValue;

        EEPROM.put(0,DANGER_LEVEL);

        BT.println("Threshold Updated");
      }
    }

    if(command == "PUMPON")
    {
      digitalWrite(RELAY_PIN,HIGH);
      relayRunning = true;
      relayStartTime = millis();

      BT.println("Pump ON");
    }

    if(command == "PUMPOFF")
    {
      digitalWrite(RELAY_PIN,LOW);
      relayRunning = false;

      BT.println("Pump OFF");
    }
  }
}

// ======================================================
// SETUP
// ======================================================

void setup()
{
  Serial.begin(9600);

  BT.begin(9600);

  pinMode(BUZZER_PIN,OUTPUT);

  pinMode(RELAY_PIN,OUTPUT);

  pinMode(GREEN_LED,OUTPUT);
  pinMode(YELLOW_LED,OUTPUT);
  pinMode(RED_LED,OUTPUT);

  digitalWrite(RELAY_PIN,LOW);

  EEPROM.get(0,DANGER_LEVEL);

  if(isnan(DANGER_LEVEL) ||
     DANGER_LEVEL < 60 ||
     DANGER_LEVEL > 100)
  {
    DANGER_LEVEL = 80;
  }

  setGreen();

  Serial.println("SYSTEM INITIALIZED");
}

// ======================================================
// LOOP
// ======================================================

void loop()
{
  readBluetoothCommands();

  // SENSOR READ EVERY 500ms

  if(millis() - previousSensorRead >= 500)
  {
    previousSensorRead = millis();

    distanceCM = getFilteredDistance();

    if(distanceCM < 0)
    {
      sensorError();
      return;
    }

    waterDepth =
      TANK_HEIGHT - distanceCM;

    if(waterDepth < 0)
      waterDepth = 0;

    levelPercent =
      (waterDepth / TANK_HEIGHT) * 100.0;

    // ----------------------------------
    // SAFE LEVEL
    // ----------------------------------

    if(levelPercent < WARNING_LEVEL)
    {
      setGreen();

      noTone(BUZZER_PIN);

      digitalWrite(RELAY_PIN,LOW);

      alarmTriggered = false;
      relayRunning = false;
    }

    // ----------------------------------
    // WARNING LEVEL
    // ----------------------------------

    else if(levelPercent >= WARNING_LEVEL &&
            levelPercent < DANGER_LEVEL)
    {
      setYellow();

      noTone(BUZZER_PIN);

      digitalWrite(RELAY_PIN,LOW);

      alarmTriggered = false;
      relayRunning = false;
    }

    // ----------------------------------
    // DANGER LEVEL
    // ----------------------------------

    else
    {
      setRed();

      if(!alarmTriggered)
      {
        alarmTriggered = true;

        alarmStartTime = millis();

        tone(BUZZER_PIN,2500);

        Serial.println("WARNING LEVEL EXCEEDED");
      }

      if(millis() - alarmStartTime >= BUZZER_DELAY)
      {
        noTone(BUZZER_PIN);

        digitalWrite(RELAY_PIN,HIGH);

        if(!relayRunning)
        {
          relayRunning = true;

          relayStartTime = millis();

          Serial.println("PUMP ACTIVATED");
        }
      }
    }
  }

  // ----------------------------------
  // PUMP SAFETY TIMER
  // ----------------------------------

  if(relayRunning)
  {
    if(millis() - relayStartTime >= PUMP_TIMEOUT)
    {
      digitalWrite(RELAY_PIN,LOW);

      relayRunning = false;

      Serial.println("Pump Safety Timeout");

      BT.println("Pump Timeout");
    }
  }

  // ----------------------------------
  // BLUETOOTH UPDATE
  // ----------------------------------

  if(millis() - previousBluetoothSend >= 1000)
  {
    previousBluetoothSend = millis();

    sendBluetoothData();
  }

  // ----------------------------------
  // SERIAL DASHBOARD
  // ----------------------------------

  if(millis() - previousSerialPrint >= 2000)
  {
    previousSerialPrint = millis();

    printDashboard();
  }
}