#include<Keypad.h>
#include<Servo.h>
#include <LiquidCrystal_I2C.h>



const byte ROWS=4;
const byte COLUMNS=4;


char hexaKeys[ROWS][COLUMNS]={
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte colPins[COLUMNS]={9,8,7,6};
byte rowPins[ROWS]={5,4,3,2};
Keypad costumKeypad=Keypad(makeKeymap(hexaKeys), colPins, rowPins, ROWS, COLUMNS);
Servo entryServo;
Servo exitServo;


#define passwordLenght 4
char password[]={'D', 'D', 'D', 'D'};

LiquidCrystal_I2C lcd(0x27, 16, 2); // set the LCD address to 0x27 for a 16 chars and 2 line display

const int buttonPin = 13;
int buttonState = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Setup completed");
  Serial.println("Keypad initiated.");
  lcd.init();         // initialize the lcd
  lcd.backlight();
  /*attach the entry servo to digital pins 10 and 11(they usually go to analog pins or the pwm 
  digital pins but these servos are continous so we can only controll the speed and the time they 
  will be spining not the angle) */
  entryServo.attach(10); 
  exitServo.attach(11);       
  pinMode(buttonPin, INPUT_PULLUP);
  
}

void loop() {
  lcd.setCursor(1, 0);
  lcd.print("Enter password:");
  char attempt[passwordLenght];
  Serial.println("Start");
  char returnedChar;
  bool flag=true;
  for(int i=0;i<passwordLenght;i++){
    returnedChar=getOneCharachter();
    attempt[i]=returnedChar;
    Serial.print("Charachter: ");
    lcd.setCursor(i+6, 1);
    lcd.print(attempt[i]);  
    Serial.println(attempt[i]);
    delay(200);
  }
  for(int i=0;i<passwordLenght;i++){
    if(attempt[i]!=password[i]){
      flag=false;
      break;
    }
  }
  if(flag){
    delay(1500);
    Serial.println("Correct");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("    Correct!");
    lcd.setCursor(0, 1);
    lcd.print("Ramp is opening");
    openServo(entryServo, 85);
    delay(5000);
    closeServo(entryServo, 100);
  }
  else{
    delay(1000);
    Serial.print("Wrong password! Try again.");
    lcd.setCursor(0, 0);
    lcd.print("Wrong password!");
    lcd.setCursor(0, 1);
    lcd.print("   Try again!");
    delay(2000);
  }
  lcd.clear();

}

char getOneCharachter(){
  char button=costumKeypad.getKey();
  while(button==NO_KEY){
    button=costumKeypad.getKey();
    if(digitalRead(buttonPin)==HIGH){
      lcd.clear();
      lcd.setCursor(1, 0);
      lcd.print("Enter password:");
      openServo(exitServo, 100);
      delay(5000);
      closeServo(exitServo, 85);
    }
  }
  return button;
}

void openServo(Servo myServo, int speed){
  myServo.write(speed);
  delay(500);
  myServo.write(90);
  return;

}

void closeServo(Servo myServo, int speed){
  myServo.write(speed);
  delay(500);
  myServo.write(90);
  return;
}
