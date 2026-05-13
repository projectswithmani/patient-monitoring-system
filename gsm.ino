#include <SoftwareSerial.h>

SoftwareSerial gsm(10, 11);

// =========================
// BUTTON PINS
// =========================
const int callButton   = 9;   // Make call
const int answerButton = 7;   // Answer incoming call
const int endButton    = 6;   // Reject / End call
const int smsButton    = 5;   // Send danger SMS

// =========================
// FLAGS
// =========================
bool called = false;
bool answered = false;
bool ended = false;
bool smsSent = false;

void setup() {

  pinMode(callButton, INPUT_PULLUP);
  pinMode(answerButton, INPUT_PULLUP);
  pinMode(endButton, INPUT_PULLUP);
  pinMode(smsButton, INPUT_PULLUP);

  pinMode(LED_BUILTIN, OUTPUT);

  digitalWrite(LED_BUILTIN, LOW);

  Serial.begin(9600);
  gsm.begin(9600);

  delay(5000);

  Serial.println("SYSTEM READY");

  gsm.println("AT");
  delay(1000);

  gsm.println("AT+CLVL=100");
  delay(1000);

  // SMS TEXT MODE
  gsm.println("AT+CMGF=1");
  delay(1000);

  Serial.println("READY");
}

void loop() {

  // ====================================
  // BUTTON 1 -> MAKE CALL
  // ====================================
  if (digitalRead(callButton) == LOW && !called) {

    Serial.println("CALLING...");

    gsm.println("ATD+917847014067;");

    digitalWrite(LED_BUILTIN, HIGH);

    called = true;

    delay(2000);
  }

  if (digitalRead(callButton) == HIGH) {
    called = false;
  }

  // ====================================
  // BUTTON 2 -> ANSWER CALL
  // ====================================
  if (digitalRead(answerButton) == LOW && !answered) {

    Serial.println("ANSWERING CALL");

    gsm.println("ATA");

    digitalWrite(LED_BUILTIN, HIGH);

    answered = true;

    delay(2000);
  }

  if (digitalRead(answerButton) == HIGH) {
    answered = false;
  }

  // ====================================
  // BUTTON 3 -> END / REJECT CALL
  // ====================================
  if (digitalRead(endButton) == LOW && !ended) {

    Serial.println("ENDING CALL");

    gsm.println("ATH");

    digitalWrite(LED_BUILTIN, LOW);

    ended = true;

    delay(2000);
  }

  if (digitalRead(endButton) == HIGH) {
    ended = false;
  }

  // ====================================
  // BUTTON 4 -> SEND DANGER SMS
  // ====================================
  if (digitalRead(smsButton) == LOW && !smsSent) {

    Serial.println("SENDING SMS");

    sendDangerSMS();

    blinkLED();

    smsSent = true;

    delay(2000);
  }

  if (digitalRead(smsButton) == HIGH) {
    smsSent = false;
  }
}

// ====================================
// SEND SMS FUNCTION
// ====================================
void sendDangerSMS() {

  gsm.println("AT+CMGF=1");
  delay(1000);

  gsm.println("AT+CMGS=\"+917847014067\"");
  delay(1000);

  gsm.print("I AM IN DANGER. PLEASE HELP ME.");

  delay(500);

  gsm.write(26); // CTRL+Z

  delay(5000);

  Serial.println("SMS SENT");
}

// ====================================
// LED BLINK FUNCTION
// ====================================
void blinkLED() {

  for (int i = 0; i < 10; i++) {

    digitalWrite(LED_BUILTIN, HIGH);
    delay(200);

    digitalWrite(LED_BUILTIN, LOW);
    delay(200);
  }
}
