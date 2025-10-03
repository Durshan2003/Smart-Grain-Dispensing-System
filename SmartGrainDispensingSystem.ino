// Libraries
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include "HX711.h"
#include <Servo.h>

// Pin Setup
#define LCD_ADDRESS   0x27
#define LCD_COLUMNS   16
#define LCD_ROWS      2

// HX711 data pin
#define LOADCELL_DT   11
//HX711 clock pin
#define LOADCELL_SCK  10
//Servo motor pin
#define SERVO_PIN     12
//IR sensor pin
#define IR_SENSOR     13

// Keypad row and column pin
#define R1 9
#define R2 8
#define R3 7
#define R4 6
#define C1 5
#define C2 4
#define C3 3
#define C4 2

// Objects
LiquidCrystal_I2C display(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);
HX711 loadcell;
Servo gateMotor;

// Keypad setup
const byte ROWS = 4, COLS = 4;
char keypadLayout[ROWS][COLS] = 
{
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {R1, R2, R3, R4};
byte colPins[COLS] = {C1, C2, C3, C4};
Keypad userKeypad = Keypad(makeKeymap(keypadLayout), rowPins, colPins, ROWS, COLS);

// Variables

// to stores user input from keypad
String enteredWeight = "";
// Target weigh
float targetGrams = 0;
// to check if dispensing is active
bool isDispensing = false;

// load cell calibration
const float calibration = 718.9;  
// to avoid overshoot
const float safeMargin = 35.0;        

// Setup function
void setup() 
{
  Serial.begin(9600);

  display.begin();
  display.backlight();
  displayMessage("System Starting...");

  loadcell.begin(LOADCELL_DT, LOADCELL_SCK);
  delay(2000);  // used to allow load cell to stable 
  loadcell.set_scale();   
  loadcell.tare();
  loadcell.set_scale(calibration);

  gateMotor.attach(SERVO_PIN);
  // Closed position
  // used to keep gate initially 
  gateMotor.write(60); 

  pinMode(IR_SENSOR, INPUT);

  resetScreen();
}

// To show message on LCD
void displayMessage(String msg) 
{
  display.clear();
  display.setCursor(0, 0);
  display.print(msg);
}

// Reset to Input Screen
void resetScreen() 
{
  displayMessage("Enter weight (g):");
  enteredWeight = ""; // used to clear previous input
}

// Get stable weight from load cell
float readStableWeight() 
{
  float total = 0;
  for (int i = 0; i < 10; i++) 
  {
    total += loadcell.get_units();
    delay(50);
  }
  return total / 10.0;
}


//Main Loop
void loop() 
{

  char pressedKey = userKeypad.getKey();

  // Handle keypad input when not dispensing
  if (pressedKey && !isDispensing) 
  {

    if (isdigit(pressedKey)) 
    {
      enteredWeight += pressedKey;
    } 
    else if (pressedKey == '*') 
    {
      // Clear input
      enteredWeight = ""; 
    } 
    else if (pressedKey == 'A') 
    {
      startDispensing();
    }

    // To show current input display
    display.setCursor(0, 1);
    display.print("                "); // clear line
    display.setCursor(0, 1);
    display.print(enteredWeight);
  }

  //Handle dispensing logic
  if (isDispensing) 
  {
    runDispensing();
  }

}

//Start Dispensing
void startDispensing() 
{

  if (enteredWeight.length() == 0) return; // to ignore if input is empty 

  float requestedWeight = enteredWeight.toFloat();

  if (requestedWeight > 1000) 
  {
    displayMessage("Max limit: 1000g");
    delay(3000);
    resetScreen();
    return;
  }

  // Check if container is placed
  if (digitalRead(IR_SENSOR) == LOW) 
  { 
    // LOW means container detected
    targetGrams = requestedWeight;
    isDispensing = true;

    displayMessage("Target: " + String(targetGrams, 1) + " g"); // Show target weight on LCD
    gateMotor.write(25);  // Open gate
    delay(1000);
  } 
  else 
  {
    displayMessage("Place container!");
    delay(3000);
    resetScreen();
  }
}

// Dispensing Process
void runDispensing() 
{
  float currentWeight = readStableWeight();

  display.setCursor(0, 1);
  display.print("Now: "); // show current weight on LCD
  display.print(currentWeight, 1);
  display.print(" g   ");

  // Check stopping condition - target weight
  if (currentWeight >= (targetGrams - safeMargin)) 
  {
    gateMotor.write(60); // Close gate
    display.setCursor(0, 1);
    display.print("Completed!       ");

    // Wait 8 seconds reset to input screen
    delay(8000);
    resetScreen();

    isDispensing = false;
  }
  delay(300);
}
