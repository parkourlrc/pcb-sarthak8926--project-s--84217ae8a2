#define R 9
#define G 10
#define B 11
#define PB 8

// --- BINARY INDICATOR LEDs ---
// Connect these to standard LEDs (with 220-ohm resistors to ground)
#define LED_BIT_0 2  // LSB (Value of 1)
#define LED_BIT_1 3  // (Value of 2)
#define LED_BIT_2 4  // (Value of 4)
#define LED_BIT_3 5  // MSB (Value of 8)

// --- MOSFET THRESHOLD CONFIGURATION ---
const int R_THRESHOLD = 40;
const int G_THRESHOLD = 50;
const int B_THRESHOLD = 55;

int rgb_val[3] = { 0, 0, 0 };
int state = 0;
const int MAX_STATES = 15;  // Increased to 15 for the new solid color states

// Updates the 4 indicator LEDs to show the current state in binary
void updateBinaryLEDs() {
  digitalWrite(LED_BIT_0, bitRead(state, 0));  // Reads the 1st bit
  digitalWrite(LED_BIT_1, bitRead(state, 1));  // Reads the 2nd bit
  digitalWrite(LED_BIT_2, bitRead(state, 2));  // Reads the 3rd bit
  digitalWrite(LED_BIT_3, bitRead(state, 3));  // Reads the 4th bit
}

// Maps standard brightness (1-255) to the specific color's active range
int applyThreshold(int val, int threshold) {
  if (val <= 0) return 0;
  if (val >= 255) return 255;
  return map(val, 1, 255, threshold, 255);
}


void breathingEffect(int r_max, int g_max, int b_max) {
  for (int i = 0; i <= 255; i++) {
    setColor((i * r_max) / 255, (i * g_max) / 255, (i * b_max) / 255);
    if (smartDelay(5)) return;
  }
  for (int i = 255; i >= 0; i--) {
    setColor((i * r_max) / 255, (i * g_max) / 255, (i * b_max) / 255);
    if (smartDelay(5)) return;
  }
}


// Sets the LED color, applying the unique threshold for each color channel
void setColor(int red, int green, int blue) {
  analogWrite(R, applyThreshold(red, R_THRESHOLD));
  analogWrite(G, applyThreshold(green, G_THRESHOLD));
  analogWrite(B, applyThreshold(blue, B_THRESHOLD));
}

// Checks if button is pressed. Returns true if state changed.
bool checkButton() {
  if (digitalRead(PB) == LOW) {
    delay(50);                     // Debounce delay
    if (digitalRead(PB) == LOW) {  // Confirm press
      state++;
      if (state >= MAX_STATES) state = 0;

      updateBinaryLEDs();  // Update the binary LEDs immediately

      // Turn off RGB LED briefly to indicate state change
      setColor(0, 0, 0);
      while (digitalRead(PB) == LOW)
        ;           // Wait for user to release button
      return true;  // State was changed
    }
  }
  return false;
}

// A custom delay that constantly checks the button.
bool smartDelay(unsigned long ms) {
  unsigned long start = millis();
  while (millis() - start < ms) {
    if (checkButton()) return true;  // Break out if button pressed
  }
  return false;
}



void strobeEffect(int r, int g, int b, int speed) {
  setColor(r, g, b);
  if (smartDelay(speed)) return;
  setColor(0, 0, 0);
  if (smartDelay(speed)) return;
}

void policeSiren() {
  for (int i = 0; i < 5; i++) {
    setColor(255, 0, 0);
    if (smartDelay(80)) return;
    setColor(0, 0, 0);
    if (smartDelay(80)) return;
  }
  for (int i = 0; i < 5; i++) {
    setColor(0, 0, 255);
    if (smartDelay(80)) return;
    setColor(0, 0, 0);
    if (smartDelay(80)) return;
  }
}

void candleFlicker() {
  setColor(255, random(50, 150), 0);
  smartDelay(random(20, 100));
}

void lightningStorm() {
  setColor(0, 0, 0);
  if (smartDelay(random(500, 2000))) return;

  setColor(255, 255, 255);
  if (smartDelay(random(20, 50))) return;
  setColor(0, 0, 0);
  if (smartDelay(random(50, 150))) return;

  setColor(200, 200, 255);
  if (smartDelay(random(20, 50))) return;
  setColor(0, 0, 0);
}

void moodFade(int speed) {
  for (int i = 0; i < 255; i++) {
    setColor(255 - i, i, 0);
    if (smartDelay(speed)) return;
  }
  for (int i = 0; i < 255; i++) {
    setColor(0, 255 - i, i);
    if (smartDelay(speed)) return;
  }
  for (int i = 0; i < 255; i++) {
    setColor(i, 0, 255 - i);
    if (smartDelay(speed)) return;
  }
}

void randomSparkle() {
  setColor(0, 0, 0);
  if (smartDelay(random(20, 100))) return;

  setColor(random(256), random(256), random(256));
  if (smartDelay(20)) return;
  setColor(0, 0, 0);
}

void toxicGlow() {
  for (int i = 50; i <= 255; i++) {
    setColor(random(0, 50), i, 0);
    if (smartDelay(8)) return;
  }
  for (int i = 255; i >= 50; i--) {
    setColor(random(0, 50), i, 0);
    if (smartDelay(12)) return;
  }
}

void warningPulse() {
  setColor(255, 0, 0);
  if (smartDelay(50)) return;

  for (int i = 255; i >= 0; i -= 5) {
    setColor(i, 0, 0);
    if (smartDelay(15)) return;
  }
  setColor(0, 0, 0);
  if (smartDelay(400)) return;
}

// New function for holding a solid color while continuing to check the button
void solidColor(int r, int g, int b) {
  setColor(r, g, b);
  smartDelay(50); // Small delay to prevent the loop from running too fast
}

// -----------------------------------------------------------------------------------------------------------

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  pinMode(PB, INPUT_PULLUP);

  // Set binary LED pins as outputs
  pinMode(LED_BIT_0, OUTPUT);
  pinMode(LED_BIT_1, OUTPUT);
  pinMode(LED_BIT_2, OUTPUT);
  pinMode(LED_BIT_3, OUTPUT);

  updateBinaryLEDs();  // Set initial state (0000) on startup
}

void loop() {
  checkButton();

  switch (state) {
    case 0: breathingEffect(255, 0, 0); break;
    case 1: breathingEffect(0, 255, 0); break;
    case 2: breathingEffect(0, 0, 255); break;
    case 3: breathingEffect(255, 255, 255); break;
    case 4: moodFade(10); break;
    case 5: strobeEffect(255, 255, 255, 50); break;
    case 6: policeSiren(); break;
    case 7: candleFlicker(); break;
    case 8: lightningStorm(); break;
    case 9: randomSparkle(); break;
    case 10: toxicGlow(); break;
    case 11: warningPulse(); break;
    case 12: solidColor(255, 0, 0); break; 
    case 13: solidColor(0, 255, 0); break;  
    case 14: solidColor(0, 0, 255); break;  
}