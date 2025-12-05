#include <Adafruit_NeoPixel.h>

int ledPin = 3;
int modePin = 7;
int powerPin = 8;
int state = 0;
int ledAmount = 60;
boolean isButton;
boolean prevIsButton;
boolean isPowerOn = true;
boolean powerCurrentState;
boolean powerState;
boolean powerPrevState;
Adafruit_NeoPixel strip(ledAmount, ledPin);

uint32_t white = strip.Color(255, 255, 255);
uint32_t warm = strip.Color(255, 66, 8);



void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  strip.begin();
  pinMode(modePin, INPUT);
  pinMode(powerPin, INPUT);
  strip.clear();
}

void loop() {
  // put your main code here, to run repeatedly:
  lights();
  // button();
  powerToggle();
}

void lights() {
  if (isPowerOn == true) {
    switch (state) {

      case 0:
        solidWhite();
        break;

      case 1:
        warmWhite();
        break;
      case 2:
        fadingBrightness(25);
        break;
      case 3:
        miamiGradient();
        break;
      case 4:
        thunderstorm();
        break;

      default:
        state = 0;
        break;
    }
    Serial.println(state);
    button();
  }
  if (isPowerOn == false) {
    for (int i = 0; i <= ledAmount; i++) {
      strip.setPixelColor(i, 0, 0, 0);
    }
    strip.show();
  }
}

void solidWhite() {
  for (int i = 0; i <= ledAmount; i++) {
    strip.setPixelColor(i, white);
    // strip.show();
  }
  strip.show();
}

void warmWhite() {

  for (int i = 0; i <= ledAmount; i++) {
    strip.setPixelColor(i, warm);
    // strip.show();
  }
  strip.show();
}

void button() {
  prevIsButton = isButton;
  isButton = digitalRead(modePin);

  if (isButton == true && prevIsButton == false) {
    state++;
    delay(100);
  }
  if (state > 4) {
    state = 0;
  }
  // Serial.println(isButton);
}

void fadingBrightness(int anInterval) {

  // static int i = strip.numPixels();
  static unsigned long startTime = millis();
  unsigned long currentTime = millis();
  static boolean isBright = false;
  static int aColor = 0;




  if (currentTime - startTime >= anInterval) {
    if (isBright == false) {
      aColor++;
      strip.fill(aColor);
      startTime = millis();
      // strip.clear();
      strip.show();
      if (aColor >= 255) {
        isBright = true;
        // i = 0;
      }
    }

    if (isBright == true) {
      aColor--;
      strip.fill(aColor);
      startTime = millis();
      // strip.clear();
      strip.show();
      if (aColor <= 0 && isBright == true) {
        isBright = false;
        // i = 0;
      }
    }
    // i %= strip.numPixels();


    // Serial.println(aColor);
    strip.show();
  }
}


void powerToggle() {

  powerPrevState = powerCurrentState;
  //update current reading of button
  powerCurrentState = digitalRead(powerPin);

  if (powerCurrentState == true && powerPrevState == false) {
    powerState = !powerState;
    //hold up and wait for bouncing to stop
    //debouncing
    delay(100);
    isPowerOn = !isPowerOn;
  }
}

// i used Gemini AI to generate all of the code for this function, i did adjust the colors on my own to get them looking proper
// i asked AI to generate interseting lighting ideas for a garage
void miamiGradient() {
  strip.clear();
  // Purple (89, 5, 245) to Orange (247, 33, 5)
  float r1 = 89, g1 = 5, b1 = 245;  // Start Color
  float r2 = 247, g2 = 33, b2 = 5;  // End Color

  for (int i = 0; i < ledAmount; i++) {
    // Math to blend the colors based on pixel position
    float ratio = (float)i / (float)ledAmount;

    int newR = r1 + (r2 - r1) * ratio;
    int newG = g1 + (g2 - g1) * ratio;
    int newB = b1 + (b2 - b1) * ratio;

    strip.setPixelColor(i, strip.Color(newR, newG, newB));
  }
  strip.show();
}

//this portion was also created using ai and adjusted by me
// i asked AI to generate interseting lighting ideas for a garage
void thunderstorm() {
  // 1. Chance for Lightning
  if (random(200) == 1) {
    // FLASH!
    for (int i = 0; i < ledAmount; i++) 
    strip.setPixelColor(i, strip.Color(255, 255, 255));
    strip.show();
    delay(150);
    // FLICKER
    for (int i = 0; i < ledAmount; i++) 
    strip.setPixelColor(i, strip.Color(0, 0, 0));
    strip.show();
    delay(50);
  }

  // 2. Return to moody background (Dim Purple)
  for (int i = 0; i < ledAmount; i++) {
    strip.setPixelColor(i, strip.Color(89, 5, 245));  // Very dim purple
  }
  strip.show();
  delay(10);
}
