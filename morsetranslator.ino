#include <MD_MAX72XX.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4

#define DATA_PIN  11
#define CLK_PIN   13
#define CS_PIN    10

MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// Morse code lookup table (A-Z)
const char* morseCode[] = {
  ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", // A-I
  ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", // J-R
  "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--.."         // S-Z
};

void setup() {
  Serial.begin(9600);
  mx.begin();
  mx.clear();
  Serial.println("Enter a sentence to convert to Morse code:");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.toUpperCase();
    translateToMorse(input);
  }
}

void translateToMorse(String text) {
  for (int i = 0; i < text.length(); i++) {
    char c = text.charAt(i);

    if (c == ' ') {
      delay(700);  // Word gap
      continue;
    }

    if (c >= 'A' && c <= 'Z') {
      const char* code = morseCode[c - 'A'];
      while (*code) {
        if (*code == '.') {
          blinkMatrix(200);
        } else if (*code == '-') {
          blinkMatrix(600);
        }
        delay(200);  // Gap between symbols
        code++;
      }
      delay(500);  // Gap between letters
    }
  }
}

void blinkMatrix(int duration) {
  // Turn ON all LEDs
  for (int col = 0; col < 32; col++) {
    mx.setColumn(col, 0xFF);
  }
  delay(duration);

  // Turn OFF all LEDs
  mx.clear();
  delay(200);  // Short pause after blink
}
