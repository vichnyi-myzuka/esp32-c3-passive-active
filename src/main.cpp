#include <Arduino.h>

constexpr int RELAY_IN_PIN = 3;
constexpr int RELAY_OUT_PIN = 5;

void setup()
{
  pinMode(RELAY_IN_PIN, OUTPUT);
  pinMode(RELAY_OUT_PIN, INPUT);
  Serial.begin(115200);
}

uint32_t lastRelayInWriteTimeMs = 0;
bool relayState = false;

uint32_t relayInWriteIntervalMs = 1000;

bool waitingForOutTransition = false;
int relayOutLevelBeforeCommand = LOW;

void turnOnRelayIn()
{
  relayOutLevelBeforeCommand = LOW;
  digitalWrite(RELAY_IN_PIN, HIGH);
  relayState = true;
  lastRelayInWriteTimeMs = millis();
  waitingForOutTransition = true;
  Serial.println("Turn on relay in, ");
}

void turnOffRelayIn()
{
  relayOutLevelBeforeCommand = HIGH;
  digitalWrite(RELAY_IN_PIN, LOW);
  relayState = false;
  lastRelayInWriteTimeMs = millis();
  waitingForOutTransition = true;
  Serial.println("Turn off relay in, ");
}

void loop()
{
  if (!relayState && millis() - lastRelayInWriteTimeMs >= relayInWriteIntervalMs)
  {
    turnOnRelayIn();
  }
  else if (relayState && millis() - lastRelayInWriteTimeMs >= relayInWriteIntervalMs)
  {
    turnOffRelayIn();
  }

  if (!waitingForOutTransition)
  {
    return;
  }

  const int relayOutLevel = digitalRead(RELAY_OUT_PIN);
  if (relayOutLevel != relayOutLevelBeforeCommand)
  {
    waitingForOutTransition = false;
    Serial.print("Relay out edge delay, dt_ms=");
    Serial.println(millis() - lastRelayInWriteTimeMs);
    return;
  }
}