//shift registers with esp32
//Hawxbox--By Jessica Hawxhurst and Dr. Grout

#include <Adafruit_NeoPixel.h>
//row 1
int neoPin = 13;
int ledCount = 192;
Adafruit_NeoPixel ring(ledCount, neoPin, NEO_GRB + NEO_KHZ800);  //ring1
const int dataPin = 15; /* Q7 */  //SR pin 9 connects SR 4 blue
const int numBits = 8; /* amt of bits in a row (each bit represents a button) */

boolean prevBits[numBits];
boolean currentBits[numBits];

boolean ringStates[numBits];

//row 2
int neoPin2 = 12;
int ledCount2 = 192;
Adafruit_NeoPixel ring2(ledCount2, neoPin2, NEO_GRB + NEO_KHZ800);  //ring2
const int dataPin2 = 4; 
const int numBits2 = 8; /* amt of bits in a row (each bit represents a button) */ 

boolean prevBits2[numBits2];
boolean currentBits2[numBits2];

boolean ringStates2[numBits2];

//row 3
int neoPin3 = 14;
int ledCount3 = 192;
Adafruit_NeoPixel ring3(ledCount3, neoPin3, NEO_GRB + NEO_KHZ800);  //ring2
const int dataPin3 = 16; 
const int numBits3 = 8; /* amt of bits in a row (each bit represents a button) */ 

boolean prevBits3[numBits3];
boolean currentBits3[numBits3];

boolean ringStates3[numBits3];

//row 4
int neoPin4 = 33;
int ledCount4 = 192;
Adafruit_NeoPixel ring4(ledCount4, neoPin4, NEO_GRB + NEO_KHZ800);  //ring2
const int dataPin4 = 17; 
const int numBits4 = 8; /* amt of bits in a row (each bit represents a button) */ 

boolean prevBits4[numBits4];
boolean currentBits4[numBits4];

boolean ringStates4[numBits4];

//row 5
int neoPin5 = 32;
int ledCount5 = 192;
Adafruit_NeoPixel ring5(ledCount5, neoPin5, NEO_GRB + NEO_KHZ800);  //ring2
const int dataPin5 = 5; 
const int numBits5 = 8; /* amt of bits in a row (each bit represents a button) */ 

boolean prevBits5[numBits5];
boolean currentBits5[numBits5];

boolean ringStates5[numBits5];

//row 6
int neoPin6 = 23;
int ledCount6 = 192;
Adafruit_NeoPixel ring6(ledCount6, neoPin6, NEO_GRB + NEO_KHZ800);  //ring2
const int dataPin6 = 18; 
const int numBits6 = 8; /* amt of bits in a row (each bit represents a button) */ 

boolean prevBits6[numBits6];
boolean currentBits6[numBits6];

boolean ringStates6[numBits6];

//row 7
int neoPin7 = 22;
int ledCount7 = 192;
Adafruit_NeoPixel ring7(ledCount7, neoPin7, NEO_GRB + NEO_KHZ800);  //ring2
const int dataPin7 = 19; 
const int numBits7 = 8; /* amt of bits in a row (each bit represents a button) */ 

boolean prevBits7[numBits7];
boolean currentBits7[numBits7];

boolean ringStates7[numBits7];

//row 8
int neoPin8 = 21;
int ledCount8 = 192;
Adafruit_NeoPixel ring8(ledCount8, neoPin8, NEO_GRB + NEO_KHZ800);  //ring2
const int dataPin8 = 26; 
const int numBits8 = 8; /* amt of bits in a row (each bit represents a button) */ 

boolean prevBits8[numBits8];
boolean currentBits8[numBits8];

boolean ringStates8[numBits8];

const int clockPin = 2; /* CP */  //SR pin 2     
const int latchPin = 25; /* PL */  //SR pin 1   

void setup() {
  Serial.begin(115200);
  Serial.println("READY!!!");
    //ring
    ring.begin();
    ring.setBrightness(50);
    pinMode(neoPin, OUTPUT);

    //2
    ring2.begin();
    ring2.setBrightness(50);
    pinMode(neoPin2, OUTPUT);

    //3
    ring3.begin();
    ring3.setBrightness(50);
    pinMode(neoPin3, OUTPUT);

    //4
    ring4.begin();
    ring4.setBrightness(50);
    pinMode(neoPin4, OUTPUT);

    //5
    ring5.begin();
    ring5.setBrightness(50);
    pinMode(neoPin5, OUTPUT);

    //6
    ring6.begin();
    ring6.setBrightness(50);
    pinMode(neoPin6, OUTPUT);

    //7
    ring7.begin();
    ring7.setBrightness(50);
    pinMode(neoPin7, OUTPUT);

    //8
    ring8.begin();
    ring8.setBrightness(50);
    pinMode(neoPin8, OUTPUT);
    

    //SR
    pinMode(dataPin, INPUT);
    pinMode(dataPin2, INPUT);
    pinMode(dataPin3, INPUT);
    pinMode(dataPin4, INPUT);
    pinMode(dataPin5, INPUT);
    pinMode(dataPin6, INPUT);
    pinMode(dataPin7, INPUT);
    pinMode(dataPin8, INPUT);


    pinMode(clockPin, OUTPUT);
    pinMode(latchPin, OUTPUT);
}

void loop() {

  // latch once for both rows
digitalWrite(latchPin, LOW);
digitalWrite(latchPin, HIGH);
delayMicroseconds(5);    //  allow register to update

// read rows inside ONE loop
for (int i = 0; i < numBits; i++) {

  // save previous
  prevBits[i]  = currentBits[i];
  prevBits2[i] = currentBits2[i];
  prevBits3[i] = currentBits3[i];
  prevBits4[i] = currentBits4[i];
  prevBits5[i] = currentBits5[i];
  prevBits6[i] = currentBits6[i];
  prevBits7[i] = currentBits7[i];
  prevBits8[i] = currentBits8[i];

  // read both SR outputs before clock pulse
  currentBits[i]  = digitalRead(dataPin);
  currentBits2[i] = digitalRead(dataPin2);
  currentBits3[i] = digitalRead(dataPin3);
  currentBits4[i] = digitalRead(dataPin4);
  currentBits5[i] = digitalRead(dataPin5);
  currentBits6[i] = digitalRead(dataPin6);
  currentBits7[i] = digitalRead(dataPin7);
  currentBits8[i] = digitalRead(dataPin8);

  // --- ROW 1 ---
  if (currentBits[i] == HIGH && prevBits[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row1 pressed");
    ringStates[i] = !ringStates[i];

    if (ringStates[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

  // --- ROW 2 ---
  if (currentBits2[i] == HIGH && prevBits2[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row2 pressed");
    ringStates2[i] = !ringStates2[i];

    if (ringStates2[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring2.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring2.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

  // --- ROW 3 ---
  if (currentBits3[i] == HIGH && prevBits3[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row3 pressed");
    ringStates3[i] = !ringStates3[i];

    if (ringStates3[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring3.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring3.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

  // --- ROW 4 ---
  if (currentBits4[i] == HIGH && prevBits4[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row4 pressed");
    ringStates4[i] = !ringStates4[i];

    if (ringStates4[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring4.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring4.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

  // --- ROW 5 ---
  if (currentBits5[i] == HIGH && prevBits5[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row5 pressed");
    ringStates5[i] = !ringStates5[i];

    if (ringStates5[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring5.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring5.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

  // --- ROW 6 ---
  if (currentBits6[i] == HIGH && prevBits6[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row6 pressed");
    ringStates6[i] = !ringStates6[i];

    if (ringStates6[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring6.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring6.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

  // --- ROW 7 ---
  if (currentBits7[i] == HIGH && prevBits7[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row7 pressed");
    ringStates7[i] = !ringStates7[i];

    if (ringStates7[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring7.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring7.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

  // --- ROW 8 ---
  if (currentBits8[i] == HIGH && prevBits8[i] == LOW) {
    Serial.print("button ");
    Serial.print(i);
    Serial.println(" row8 pressed");
    ringStates8[i] = !ringStates8[i];

    if (ringStates8[i] == HIGH) {
      for (int j = 0; j <= 23; j++) {
        ring8.setPixelColor(j + (i * 24), 255, 0, 255);
      }
    } else {
      for (int j = 0; j <= 23; j++) {
        ring8.setPixelColor(j + (i * 24), 0, 0, 0);
      }
    }
  }

   // shift registers one bit
  digitalWrite(clockPin, HIGH);
  digitalWrite(clockPin, LOW);
}

  ring.show();
  ring2.show();
  ring3.show();
  ring4.show();
  ring5.show();
  ring6.show();
  ring7.show();
  ring8.show();
}


//older code below

//   digitalWrite(latchPin, LOW);
//   digitalWrite(latchPin, HIGH);

// //row 1
//   for (int i = 0; i < numBits; i++) {
//     prevBits[i] = currentBits[i];  // updates prevBits to be the bits from last frame
//     int bit = digitalRead(dataPin);
//     currentBits[i] = bit;  // updates currentBits to be the bits from current frame
//     if (currentBits[i] == HIGH && prevBits[i] == LOW) {
//       Serial.print("button ");
//       Serial.print(i);
//       Serial.println(" was pressed.");
//       ringStates[i] = !ringStates[i];

//       if (ringStates[i] == HIGH) {
//         Serial.print("1");
//         for (int j = 0; j <= 23; j++) {  //0-23, 24-47, 48-71
//           ring.setPixelColor(j + (i * 24), 255, 0, 255);
//         }
//         //Serial.println(i);
//       } 
//       else if (ringStates[i] == LOW) {
//         Serial.print("0");
//         for (int j = 0; j <= 23; j++) {  //0-23, 24-47, 48-71
//           ring.setPixelColor(j + (i * 24), 0, 0, 0);
//         }
//       }
//     }
//     digitalWrite(clockPin, HIGH);  // Shift out the next bit
//     digitalWrite(clockPin, LOW);
//   }

//   //row 2
//   for (int i = 0; i < numBits2; i++) {
//     prevBits2[i] = currentBits2[i];  // updates prevBits to be the bits from last frame
//     int bit = digitalRead(dataPin2);
//     currentBits2[i] = bit;  // updates currentBits to be the bits from current frame
//     if (currentBits2[i] == HIGH && prevBits2[i] == LOW) {
//       Serial.print("button ");
//       Serial.print(i);
//       Serial.println(" was pressed.");
//       ringStates2[i] = !ringStates2[i];

//       if (ringStates2[i] == HIGH) {
//         Serial.print("1");
//         for (int j = 0; j <= 23; j++) {  //0-23, 24-47, 48-71
//           ring2.setPixelColor(j + (i * 24), 255, 0, 255);
//         }
//         //Serial.println(i);
//       } 
//       else if (ringStates2[i] == LOW) {
//         Serial.print("0");
//         for (int j = 0; j <= 23; j++) {  //0-23, 24-47, 48-71
//           ring2.setPixelColor(j + (i * 24), 0, 0, 0);
//         }
//       }
//     }
//     digitalWrite(clockPin, HIGH);  // Shift out the next bit
//     digitalWrite(clockPin, LOW);
//   }

//   // Serial.println();
//   ring.show();
//   ring2.show();

// }
