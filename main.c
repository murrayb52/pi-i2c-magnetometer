#include <stdio.h>
#include "src/qmc5883L.h"
#include <time.h> // delay function

void delay(int number_of_seconds);

int main(int argc, char *argv[]) {
  who_am_i();

  if (!initDevice()) {
    printf("ERROR! Failed to initialize device\n.\n");
  }

  while(1) {
    int16_t x = 0;
    int16_t y = 0;
    int16_t z = 0;
    getMagData(&x, &y, &z);
    clock_t timeNow = clock();
    printf("Time: %ld, X: %d, Y: %d, Z: %d\n", timeNow / CLOCKS_PER_SEC, x, y, z);

    delay(1000); // Delay for 1 second before the next reading
  }
  return 0;
};

void delay(int milliseconds) {
	// Converting time into ticks
	int ticks = (CLOCKS_PER_SEC * milliseconds) / 1000;

	// Storing start time
	clock_t start_time = clock();

	// looping till required time is not achieved
	while (clock() < start_time + ticks) {
    // Do nothing  
  }
}