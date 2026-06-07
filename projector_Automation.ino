/*
   ====================================================================
   SMART CLASSROOM PROJECTOR AUTOMATION SYSTEM
   UPDATED: 30 seconds delay for ON signal
   IR LED blinks 10 times for ON signal (increased from 4)
   ====================================================================
   
   CONNECTIONS:
   - Ultrasonic TRIG → D12
   - Ultrasonic ECHO → D13
   - Red LED (220Ω) → D8
   - Green LED (220Ω) → D9
   - Yellow LED (220Ω) → D10
   - IR LED (100Ω) → D3
   ====================================================================
*/

#include <IRremote.h>

// ==================== PIN DEFINITIONS ====================
const int trigPin = 12;
const int echoPin = 13;
const int redLed = 8;
const int greenLed = 9;
const int yellowLed = 10;
const int irLedPin = 3;

// ==================== PROJECTOR HEX CODES ====================
const unsigned long VIEWSONIC_POWER_ON = 0x5D110034;     // ViewSonic projector ON code
const unsigned long VIEWSONIC_POWER_OFF = 0x5E110034;    // ViewSonic projector OFF code

unsigned long PROJECTOR_ON_CODE = VIEWSONIC_POWER_ON;
unsigned long PROJECTOR_OFF_CODE = VIEWSONIC_POWER_OFF;

// ==================== IR SETUP ====================
IRsend irsend;

// ==================== VARIABLES ====================
long duration;
int distance;
int smoothedDistance;
const int numReadings = 5;
int readings[numReadings];
int readIndex = 0;
int total = 0;

bool projectorOn = false;
bool personCurrentlyDetected = false;
unsigned long personDetectedStartTime = 0;
unsigned long inactivityStartTime = 0;

// ========== TIMING CONSTANTS ==========
const unsigned long TURN_ON_DELAY = 30000;      // 30 SECONDS for ON signal
const unsigned long INACTIVITY_TIMEOUT = 120000; // 2 MINUTES for OFF signal

// ========== IR SIGNAL SETTINGS (UPDATED) ==========
const int IR_SIGNAL_REPEAT_COUNT = 5;    // IR signal 5 times bhejega
const int IR_BLINK_COUNT_ON = 10;        // 🔴 ON signal ke liye IR LED 10 times blink karega (INCREASED)
const int IR_BLINK_COUNT_OFF = 4;        // 🟢 OFF signal ke liye IR LED 4 times blink karega

// ==================== SETUP ====================
void setup()
{
  Serial.begin(9600);
  Serial.println("=========================================");
  Serial.println("Smart Classroom Projector System Ready");
  Serial.println("=========================================");
  Serial.print("ON Signal Delay: ");
  Serial.print(TURN_ON_DELAY / 1000);
  Serial.println(" seconds");
  Serial.print("ON Signal: IR LED will blink ");
  Serial.print(IR_BLINK_COUNT_ON);
  Serial.println(" times");
  Serial.print("OFF Signal: IR LED will blink ");
  Serial.print(IR_BLINK_COUNT_OFF);
  Serial.println(" times");
  Serial.println("=========================================");
  
  // Initialize pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(yellowLed, OUTPUT);
  pinMode(irLedPin, OUTPUT);
  
  // Initialize all LEDs to OFF
  digitalWrite(redLed, LOW);
  digitalWrite(greenLed, LOW);
  digitalWrite(yellowLed, LOW);
  digitalWrite(irLedPin, LOW);
  
  // Initialize moving average array
  for (int i = 0; i < numReadings; i++)
  {
    readings[i] = 0;
  }
  
  // TEST ALL LEDs at startup
  Serial.println("Testing LEDs...");
  
  digitalWrite(redLed, HIGH);
  delay(300);
  digitalWrite(redLed, LOW);
  
  digitalWrite(greenLed, HIGH);
  delay(300);
  digitalWrite(greenLed, LOW);
  
  digitalWrite(yellowLed, HIGH);
  delay(300);
  digitalWrite(yellowLed, LOW);
  
  // Test IR LED (5 blinks at startup)
  for (int i = 0; i < 5; i++)
  {
    digitalWrite(irLedPin, HIGH);
    delay(100);
    digitalWrite(irLedPin, LOW);
    delay(100);
  }
  
  Serial.println("System Ready!");
  Serial.println("Place hand in front of ultrasonic sensor for 30 seconds");
  Serial.println("=========================================");
  delay(1000);
}

// ==================== GET RAW DISTANCE ====================
int getRawDistance()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH, 30000);
  
  if (duration == 0) return 999;
  
  int dist = duration * 0.034 / 2;
  if (dist < 2 || dist > 400) return 999;
  
  return dist;
}

// ==================== GET SMOOTHED DISTANCE ====================
int getSmoothedDistance()
{
  int rawDistance = getRawDistance();
  if (rawDistance == 999) return 999;
  
  total = total - readings[readIndex];
  readings[readIndex] = rawDistance;
  total = total + readings[readIndex];
  readIndex = (readIndex + 1) % numReadings;
  
  return total / numReadings;
}

// ==================== TURN OFF ALL TESTING LEDs ====================
void turnOffAllTestingLEDs()
{
  digitalWrite(redLed, LOW);
  digitalWrite(greenLed, LOW);
  digitalWrite(yellowLed, LOW);
}

// ==================== UPDATE TESTING LEDs (Continuously ON) ====================
void updateTestingLEDsByDistance(int dist)
{
  turnOffAllTestingLEDs();
  
  if (dist >= 0 && dist <= 50)
  {
    digitalWrite(redLed, HIGH);
    Serial.print("RED LED ON - Distance: ");
    Serial.print(dist);
    Serial.println(" cm (0-50 cm)");
  }
  else if (dist > 50 && dist <= 100)
  {
    digitalWrite(greenLed, HIGH);
    Serial.print("GREEN LED ON - Distance: ");
    Serial.print(dist);
    Serial.println(" cm (51-100 cm)");
  }
  else if (dist > 100 && dist <= 150)
  {
    digitalWrite(yellowLed, HIGH);
    Serial.print("YELLOW LED ON - Distance: ");
    Serial.print(dist);
    Serial.println(" cm (101-150 cm)");
  }
  else
  {
    Serial.print("ALL LEDs OFF - Distance: ");
    Serial.print(dist);
    Serial.println(" cm (>150 cm)");
  }
}

// ==================== SEND IR COMMAND (UPDATED: Different blink counts for ON/OFF) ====================
void sendProjectorCommand(unsigned long command, String commandName, int blinkCount)
{
  Serial.print("Sending IR signal: ");
  Serial.println(commandName);
  Serial.print("IR LED will blink ");
  Serial.print(blinkCount);
  Serial.println(" times");
  
  // Send IR signal multiple times for reliability
  for (int i = 0; i < IR_SIGNAL_REPEAT_COUNT; i++)
  {
    irsend.sendNEC(command, 32);
    delay(50);  // Small gap between signals
  }
  
  // BLINK IR LED multiple times for visual feedback
  for (int i = 0; i < blinkCount; i++)
  {
    digitalWrite(irLedPin, HIGH);
    delay(100);  // Longer blink for better visibility
    digitalWrite(irLedPin, LOW);
    delay(100);
  }
  
  Serial.println("IR signal transmitted successfully!");
}

// ==================== MAIN LOOP ====================
void loop()
{
  // Get stable distance reading
  smoothedDistance = getSmoothedDistance();
  
  // ========== 1. UPDATE TESTING LEDs (Red, Green, Yellow) ==========
  if (smoothedDistance != 999)
  {
    updateTestingLEDsByDistance(smoothedDistance);
  }
  else
  {
    turnOffAllTestingLEDs();
    Serial.println("WARNING: No sensor reading!");
  }
  
  // ========== 2. PROJECTOR CONTROL LOGIC ==========
  // Projector turns ON only when person is within 0-50 cm for 30 seconds
  
  if (smoothedDistance != 999 && smoothedDistance <= 50)
  {
    // Person in RED ZONE (0-50 cm)
    if (!personCurrentlyDetected)
    {
      personCurrentlyDetected = true;
      personDetectedStartTime = millis();
      Serial.println(">>> Teacher detected at podium!");
      Serial.print("Starting ");
      Serial.print(TURN_ON_DELAY / 1000);
      Serial.println("-second timer for ON signal...");
    }
    
    // Calculate remaining time for ON signal
    unsigned long elapsedTime = millis() - personDetectedStartTime;
    unsigned long remainingTime = (TURN_ON_DELAY - elapsedTime) / 1000;
    
    // Show countdown every 5 seconds
    if (remainingTime > 0 && (elapsedTime % 5000 < 100)) {
      Serial.print("⏱️ ON signal in: ");
      Serial.print(remainingTime);
      Serial.println(" seconds");
    }
    
    // Turn projector ON after 30 continuous seconds
    if (!projectorOn && (elapsedTime >= TURN_ON_DELAY))
    {
      projectorOn = true;
      Serial.println("=========================================");
      Serial.println("✅ 30 seconds confirmed! Teacher is at podium");
      Serial.println("Turning projector ON...");
      Serial.println("=========================================");
      // 🔴 ON signal ke liye 10 times blink
      sendProjectorCommand(PROJECTOR_ON_CODE, "PROJECTOR POWER ON", IR_BLINK_COUNT_ON);
      Serial.println("=========================================");
      Serial.println(">>> PROJECTOR IS NOW ON <<<");
      Serial.println("=========================================");
    }
    
    // Reset inactivity timer (teacher is present)
    inactivityStartTime = millis();
  }
  else
  {
    // Person left the RED ZONE
    if (personCurrentlyDetected)
    {
      personCurrentlyDetected = false;
      inactivityStartTime = millis();
      Serial.println("Teacher left podium. Starting OFF timer...");
    }
    
    // Turn projector OFF after inactivity timeout
    if (projectorOn && (millis() - inactivityStartTime >= INACTIVITY_TIMEOUT))
    {
      projectorOn = false;
      Serial.println("=========================================");
      Serial.println("⏰ Timeout completed! No teacher detected");
      Serial.println("Turning projector OFF...");
      Serial.println("=========================================");
      // 🟢 OFF signal ke liye 4 times blink
      sendProjectorCommand(PROJECTOR_OFF_CODE, "PROJECTOR POWER OFF", IR_BLINK_COUNT_OFF);
      Serial.println("=========================================");
      Serial.println(">>> PROJECTOR IS NOW OFF <<<");
      Serial.println("=========================================");
    }
  }
  
  // ========== 3. DISPLAY STATUS ==========
  Serial.print("Projector Status: ");
  Serial.println(projectorOn ? "ON" : "OFF");
  
  // Show countdown timers
  if (personCurrentlyDetected && !projectorOn)
  {
    unsigned long remaining = (TURN_ON_DELAY - (millis() - personDetectedStartTime)) / 1000;
    Serial.print("⏱️ Projector will turn ON in: ");
    Serial.print(remaining);
    Serial.println(" seconds");
  }
  
  if (!personCurrentlyDetected && projectorOn)
  {
    unsigned long remainingSec = (INACTIVITY_TIMEOUT - (millis() - inactivityStartTime)) / 1000;
    Serial.print("⏱️ Projector will turn OFF in: ");
    Serial.print(remainingSec);
    Serial.println(" seconds");
  }
  
  Serial.println("------------------");
  delay(300);
}