#include <Keyboard.h>
const int rows = 3;
const int cols = 3;

int rowPins[rows] = {2, 3, 4}; 
int colPins[cols] = {5, 6, 7}; 

char keyMap[rows][cols] = {
  // Inversed logic due to error when designing PCB
   {'Q', 'R', 'U'},
  {'W', 'T', 'I'},
  {'E', 'Y', 'O'}
};

void setup() {
  // Initialize the row pins as outputs and set them HIGH
  for (int r = 0; r < rows; r++) {
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }

  // Initialize column pins as inputs with internal pull-up resistors
  for (int c = 0; c < cols; c++) {
    pinMode(colPins[c], INPUT_PULLUP);
  }

  // Start the keyboard emulation
  Keyboard.begin();
}

void loop() {
  // Scan the matrix
  for (int r = 0; r < rows; r++) {
    // Pull current row low
    digitalWrite(rowPins[r], LOW);

    for (int c = 0; c < cols; c++) {
      // Check if button is pressed (LOW state)
      if (digitalRead(colPins[c]) == LOW) {
        char keyPressed = keyMap[r][c];
        
        // Send the character via native USB
        Keyboard.write(keyPressed);
        
        // Debounce delay
        delay(300); 
      }
    }

    // Return current row high before moving to next
    digitalWrite(rowPins[r], HIGH);
  }
}
