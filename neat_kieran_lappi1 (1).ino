#include <Keypad.h>
#include <Adafruit_NeoPixel.h>

//NeoPixel ring
const int ringPin = 10;
const int numPixels = 16;

//potentiometer
const int potPin = A0;

Adafruit_NeoPixel ring(numPixels, ringPin, NEO_GRB + NEO_KHZ800);

//keypad setup
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

//variables
int mode = 1;
int brightness = 100;
int rainbowOffset = 0;
int policeOffset = 0;

unsigned long previousMillis = 0;

//setup with rainbow initially,medium brightness
void setup() {
  Serial.begin(9600);
  Serial.println("Rainbow display ready");

  ring.begin();
  ring.setBrightness(brightness);
  ring.show();
}

//main functions
void loop() {
  char key = keypad.getKey();

  if (key) {
    handleKey(key);

    Serial.print("Mode: ");
    Serial.print(mode);
    Serial.print("  Brightness: ");
    Serial.println(brightness);
  }

  int potValue = analogRead(potPin);

  //potentiometer controls effect speed
  //clockwise = slow, anticlockwise= fast
  int speedDelay = map(potValue, 0, 1023, 300, 20);

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= speedDelay) {
    previousMillis = currentMillis;
    updateDisplay();
  }
}
//key characteristics and lighting styles
void handleKey(char key) {
  if (key >= '0' && key <= '9') {
    mode = key - '0';
  }

  if (key == '*') {
    brightness -= 20;
    if (brightness < 10) {
      brightness = 10;
    }
    ring.setBrightness(brightness);
  }

  if (key == '#') {
    brightness += 20;
    if (brightness > 255) {
      brightness = 255;
    }
    ring.setBrightness(brightness);
  }

  if (key == 'A') {
    mode = 1;     //rainbow
  }

  if (key == 'B') {
    mode = 9;     //fire
  }

  if (key == 'C') {
    mode = 10;     //police
  }

  if (key == 'D') {
    mode = 0;       //off
  }
}
//actual colour values to key nmbr
void updateDisplay() {
  if (mode == 0) {
    solidColour(0, 0, 0);
  }
  else if (mode == 1) {
    rainbow();
  }
  else if (mode == 2) {
    solidColour(255, 0, 0);  //red
  }
  else if (mode == 3) {
    solidColour(0, 255, 0);  //green
  }
  else if (mode == 4) {
    solidColour(0, 0, 255); //blue
  }
  else if (mode == 5) {
    solidColour(180, 0, 255);//purple
  }
  else if (mode == 6) {
    solidColour(255, 150, 0);//yellow/orange
  }
  else if (mode == 7) {
    solidColour(0, 255, 255);///cyan
  }
  else if (mode == 8) {
    solidColour(120, 120, 120);//softer white, more stable
  }
  else if (mode == 9) {
    fireEffect();
  }
  else if (mode == 10) {
    policeEffect();
  }
}
//standard colour
void solidColour(int red, int green, int blue) {
  for (int i = 0; i < numPixels; i++) {
    ring.setPixelColor(i, ring.Color(red, green, blue));
  }

  ring.show();
}
//rainbow effect, transition
void rainbow() {
  for (int i = 0; i < numPixels; i++) {
    int colourValue = (i * 256 / numPixels + rainbowOffset) & 255;
    ring.setPixelColor(i, Wheel(colourValue));
  }

  ring.show();

  rainbowOffset++;
  if (rainbowOffset >= 256) {
    rainbowOffset = 0;
  }
}
//fire with movement
void fireEffect() {
  for (int i = 0; i < numPixels; i++) {
    int flameType = random(0, 5);

    if (flameType == 0) {
      ring.setPixelColor(i, ring.Color(255, 0, 0)); //red
    }
    else if (flameType == 1) {
      ring.setPixelColor(i, ring.Color(255, 60, 0));   //red-orange
    }
    else if (flameType == 2) {
      ring.setPixelColor(i, ring.Color(255, 120, 0)); //orange
    }
    else if (flameType == 3) {
      ring.setPixelColor(i, ring.Color(255, 180, 20)); //yellow flame
    }
    else {
      ring.setPixelColor(i, ring.Color(80, 0, 0));//dark ember red
    }
  }

  ring.show();
}
//red and blue, movement
void policeEffect() {
  ring.clear();

  for (int i = 0; i < numPixels; i++) {
    int position = (i + policeOffset) % numPixels;

    if (position < numPixels / 2) {
      ring.setPixelColor(i, ring.Color(255, 0, 0)); //red half
    }
    else {
      ring.setPixelColor(i, ring.Color(0, 0, 255));//blue half
    }
  }

  ring.show();

  policeOffset++;
  if (policeOffset >= numPixels) {
    policeOffset = 0;
  }
}

uint32_t Wheel(byte pos) {
  pos = 255 - pos;

  if (pos < 85) {
    return ring.Color(255 - pos * 3, 0, pos * 3);
  }

  if (pos < 170) {
    pos -= 85;
    return ring.Color(0, pos * 3, 255 - pos * 3);
  }

  pos -= 170;
  return ring.Color(pos * 3, 255 - pos * 3, 0);
}