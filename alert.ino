/*
=========================================
SMART SECURITY ALERT SYSTEM
Using:
- Ultrasonic Sensor
- GSM SIM800L
- LED
- Buzzer

FUNCTION:
If object distance is below 20 cm:
1. LED turns ON
2. Buzzer turns ON
3. SMS sent to Admin
4. Call made to Admin

Designed for Proteus Simulation
=========================================
*/

#include <SoftwareSerial.h>
#include<HTTPClient.h>
// GSM RX, TX
SoftwareSerial gsm(2, 3);
String phonenumber="+250794492778";


// Ultrasonic Pins
#define TRIG_PIN 9
#define ECHO_PIN 10

// Output Devices
#define LED_PIN 6
#define BUZZER_PIN 7

// Variables
long duration;
float distance;

// To avoid repeated SMS/calls
bool alertSent = false;

void setup()
{
  // Serial Monitor
  Serial.begin(9600);

  // GSM Serial
  gsm.begin(9600);

  // Pin Modes
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Outputs OFF initially
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("SYSTEM STARTED");

  delay(3000);

  // Test GSM
  gsm.println("AT");
  delay(1000);

  gsm.println("AT+CMGF=1"); // SMS text mode
  delay(1000);
}

void loop()
{
  // Trigger Ultrasonic
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Read Echo
  duration = pulseIn(ECHO_PIN, HIGH);

  // Convert to distance in cm
  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Detect Motion/Object
  if (distance > 0 && distance <= 20)
  {
    // Turn ON alarm devices
    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);

    Serial.println("INTRUDER DETECTED!");

    // Send alert once
    if (!alertSent)
    {
      sendSMS();
      makeCall();

      alertSent = true;
    }
  }
  else
  {
    // Turn OFF devices
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    alertSent = false;
  }

  delay(1000);
}

// FUNCTION TO SEND SMS
void sendSMS()
{
  Serial.println("Sending SMS...");

  gsm.println("AT+CMGF=1");
  delay(1000);

  // Replace with admin number
  gsm.println("AT+CMGS=\"+250794492778\"");
  delay(1000);

  gsm.println("ALERT! Motion Detected Near Your Home.");
  delay(1000);

  // CTRL+Z to send SMS
  gsm.write(26);

  delay(100);

  Serial.println("SMS SENT");
}

// FUNCTION TO MAKE CALL
void makeCall()
{
  Serial.println("Calling Admin...");

  // Replace with admin number
  gsm.println("ATD+250794492778;");

  delay(100);

  // Hang call
  gsm.println("ATH");
 
  Serial.println("CALL ENDED");
}