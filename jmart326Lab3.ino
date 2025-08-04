/* Jesse Martinez, 658653608, jmart326, TA: Amir 
   Lab 3 - LCD
   Description - This code is supposed to take a quote of the users choice and scroll it
                 over the top row of the LCD while also having my name displayed on the 
                 bottom row of the LCD(the name cannot scroll with quote). In order to 
                 make only the top row scroll, I needed to create some if statements to 
                 handle certain conditions, such as: characters 0-15, the end character,
                 whether or not to start over in the string, or if it prints the entire string.
                 After it scrolls through the first row, it will print out the name at the 
                 bottom while being centered. 
   References -  https://www.arduino.cc/en/Tutorial/LiquidCrystalScroll
                 https://www.arduino.cc/reference/en/libraries/liquidcrystal/
                 https://www.baldengineer.com/arduino-lcd-display-tips.html
*/
#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

int stringStart = 0;
int stringEnd = 0;
int scrollCursor = 16; //screen width
String quote = "This too, shall pass";


void setup() {
  lcd.begin(16, 2);
}

void loop() {
  // Your quote to be scrolled
  lcd.setCursor(scrollCursor, 0);
  lcd.print(quote.substring(stringStart, stringEnd)); //grabs each character
  
  delay(350);
  lcd.clear();
  if(stringStart == 0 && scrollCursor > 0){ //will print out characters from 0-15(length of screen)
    scrollCursor--;                         //cursor goes from 16 to 0
    stringEnd++;                            // T, h, i, s ...
  }
  else if(stringStart == stringEnd){ //start over
    stringStart = stringEnd = 0;
    scrollCursor = 16; //screen width
  }
  else if (stringEnd == quote.length() && scrollCursor == 0){ //end character
    stringStart++;
  }
  else{ //print from 1 to 16 to end character
    stringStart++;
    stringEnd++;
  }
  
  lcd.setCursor(0, 1);

  // Your name/nickname formatted using sprintf()
  char yourName[8]; //array buffer 
  sprintf(yourName, "%-1s", "Jesse");

  // Calculate the starting position to center the name
  int startPosition = max(0, (16 - strlen(yourName)) / 2);

  lcd.setCursor(startPosition, 1);
  lcd.print(yourName);

  delay(100);
}
