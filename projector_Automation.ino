#include <IRremote.h>
#include <NewPing.h>

#define IR_SEND_PIN     3
#define IR_RECEIVE_PIN  2
#define LED_PIN         7
#define TRIG_PIN        A4
#define ECHO_PIN        A5

#define PROJECTOR_ON_CODE  0xF00FF483
#define IR_BITS            32
#define DETECT_DISTANCE_CM 10

NewPing sonar(TRIG_PIN, ECHO_PIN, 200);    //Ultrasonic sensor ka object bana raha hai(maximum range 200cm tak check karega)

void setup() {
  Serial.begin(9600);                     //  Serial Monitor on karo taake messages dekh sako
  IrSender.begin(IR_SEND_PIN);           //IR transmitter ready karo pin 3 py
  IrReceiver.begin(IR_RECEIVE_PIN);     //IR receiver ready karo pin 2 py
  pinMode(LED_PIN, OUTPUT);            //LED pin ko output mode py set karo
  Serial.println("Ready!");           //Serial Monitor mein "Ready!" print karo


}

void loop() {

  // ── Distance lo ──
  delay(30);                       //sensor ko 30ms deta hai stable reading lene k liye
  int distance = sonar.ping_cm(); //ultrasonic sensor se distance cm mein lo aur distance mein store karo

  if (distance > 0 && distance <= DETECT_DISTANCE_CM) {
    // ── Hand hai → LED on (1st wali) ──
    Serial.print("Hand detected! Distance: ");
    Serial.print(distance);
    Serial.println("cm — LED on");
    digitalWrite(LED_PIN, HIGH);

    // ── Signal bhejo → LED on (2nd wali) ──
    Serial.println("Signal bhej raha hun...");
    IrSender.sendNEC(PROJECTOR_ON_CODE, IR_BITS);
    Serial.println("Signal bheja! ✓ — LED on");
    digitalWrite(LED_PIN, HIGH);
    // delay(500);
    digitalWrite(LED_PIN, LOW);

    // ── Receiver check ──
    delay(200);
    if (IrReceiver.decode()) {
      Serial.print("Signal mila! Hex: 0x");
      Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
      IrReceiver.resume();
    }

    delay(2000); // Dobara trigger hone se rokne k liye
  }
}


