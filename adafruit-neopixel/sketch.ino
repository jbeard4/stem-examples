// NeoPixel Ring simple sketch (c) 2013 Shae Erisson
// Modifications (c) 2025 Jacob Beard
// Released under the GPLv3 license to match the rest of the
// Adafruit NeoPixel library

#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
 #include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

// Which pin on the Arduino is connected to the NeoPixels?
#define PIN        6 // On Trinket or Gemma, suggest changing this to 1

// How many NeoPixels are attached to the Arduino?
#define NUMPIXELS 39 // Popular NeoPixel ring size

#define NUM_PIXELS_TO_ANIMATE 5
#define MAXBRIGHTNESS 255

// When setting up the NeoPixel library, we tell it how many pixels,
// and which pin to use to send signals. Note that for older NeoPixel
// strips you might need to change the third parameter -- see the
// strandtest example for more information on possible values.
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

#define DELAYVAL 50 // Time (in milliseconds) to pause between pixels

bool isFirstIteration = true;

void setup() {
  Serial.begin(9600);
  // These lines are specifically to support the Adafruit Trinket 5V 16 MHz.
  // Any other board, you can remove this part (but no harm leaving it):
#if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
  clock_prescale_set(clock_div_1);
#endif
  // END of Trinket-specific code.

  pixels.begin(); // INITIALIZE NeoPixel strip object (REQUIRED)
}

void loop() {
  pixels.clear(); // Set all pixel colors to 'off'

  theaterChase(DELAYVAL);
}

void drawWithGradient(int i){
     //Serial.println(i);
      
      // count backwards
      for(int j=NUM_PIXELS_TO_ANIMATE; j >= 0; j--){
        float brightnessFactor = j / (float)NUM_PIXELS_TO_ANIMATE;
        int brightness = (int)(MAXBRIGHTNESS * brightnessFactor);
        if(j < NUM_PIXELS_TO_ANIMATE){
            brightness = (int)(25 * brightnessFactor);
        }
        if(brightness == 0){
          brightness = 1;
        }
        int k = i + j;
        //Serial.println(k);
        //char *hello_world = (char*)malloc(100 * sizeof(char));
        //sprintf(hello_world, "brightnessFactor %.2f brightness %d i %d j %d k %d", brightnessFactor, brightness, i, j, k);
        //Serial.println(hello_world);
        if(k < NUMPIXELS && k >= 0){
          pixels.setPixelColor(k, pixels.Color(  0,   0, brightness)); // Set pixel 'c' to value 'color'
        }
      }
      
}

// Theater-marquee-style chasing lights. Pass in a color (32-bit value,
// a la strip.Color(r,g,b) as mentioned above), and a delay time (in ms)
// between frames.
void theaterChase(int wait) {
  // step through
  for(int i=isFirstIteration ? 0 : NUM_PIXELS_TO_ANIMATE; i<NUMPIXELS + NUM_PIXELS_TO_ANIMATE; i++) { 
    pixels.clear();         //   Set all pixels in RAM to 0 (off)
    if(i >= NUMPIXELS){
      drawWithGradient(i % NUMPIXELS);
    }
    drawWithGradient(i);
      
    pixels.show(); // Update strip with new contents
    delay(wait);  // Pause for a moment
  }
  isFirstIteration = false;
}


