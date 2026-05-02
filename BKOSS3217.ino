#include "BKOSS.h"

// Het kan zijn dat deze pinnen not moeten veranderen, maar ze lijken nu goed te staan.
#define MOSI 6 //PB5
#define MISO 7 //PB4
#define ID   3 //PA7
#define PCK  4 //PB7
#define SCK  5 //PB6

#define ACCU_V_READ  18  //PA1
#define ACCU1        A4  // PA4
#define ACCU2        A3  // PA3
#define ACCU3        A2  // PA2

#define BKOSSV 3217

void setup() {
  bkoss_setup();
}

void loop() {
  bkoss_loop();
}