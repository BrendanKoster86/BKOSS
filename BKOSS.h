void bkoss_setup();
void bkoss_loop();

#define VERSIE "0.4"

#include <avr/sleep.h>

bool sleeping = false;

String command;

long baud_rate;
int s_delay; // Vertraging rond Seriele klokslag
int p_delay; // Vertraging rond Parralelle klokslag
int r_delay; // Vertraging bij wachten in loop

int io_timeout;  // Aantal seconde dat een overdracht van IO mag duren.

