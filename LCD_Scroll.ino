/*

  LCD Scrool
  by Marcelo Campos - Garoa Hacker Clube
  ver 0 - inicial 02DEZ2025

Ligações:
    LCD           | WEMOS ESP WROOM-02
1	  VSS	Ground (0V)
2	  VDD	
3	  VO	Contrast 
4	  RS              D7
5	  R/W             GND54 
6	  E	              D6
11	D4	            D5
12	D5	            D2
13	D6	            D1
14	D7	            D0
15	A	              22R p/ VDD
16	K	              GND


*/


#include <LiquidCrystal.h>

const int rs = D7, en = D6, d4 = D5, d5 = D3, d6 = D2, d7 = D1;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
String sMessageScrool = "pix@garoa.net.br";
String sMessageFix = "Pix do Garoa";

int x_init = 20;
int y_init = 1;

int qtd_Cols = 20;

int x_cursor = x_init;
int y_cursor = y_init;
int shiftInterval = 250;

void printMessageFix()
{
  lcd.setCursor((qtd_Cols - sMessageFix.length()) / 2, y_init == 1 ? 0 : 1);  // Centraliza / escolhe linha inversa da msg scroll
  lcd.print(sMessageFix);  
}

void setup() 
{
  // pinMode(_LED_BUILTIN, OUTPUT);
  // digitalWrite(_LED_BUILTIN, HIGH);

  Serial.begin(115200);
  lcd.begin(qtd_Cols, 2);

  Serial.println("\r\n\r\n LCD init");
 printMessageFix();

  lcd.setCursor(x_init, y_init);
  lcd.print(sMessageScrool);

  delay(1000);
}

void loop() 
{

  for (int positionCounter = 0; positionCounter != qtd_Cols +1; positionCounter++) 
  {
    int pos = x_cursor -positionCounter;
    lcd.setCursor(pos, y_cursor);
    lcd.print(sMessageScrool);


    if(pos - qtd_Cols > sMessageScrool.length()  )
    for(int j = pos + sMessageScrool.length(); j < qtd_Cols; j++)
    {
      lcd.setCursor(j, y_cursor);
      lcd.print(" ");
    }   
    delay(shiftInterval);
    yield();
  }

  Serial.println(" LCD msg ok");
  delay(3000);

  yield();

  lcd.clear();
  printMessageFix();

  for(int positionCounter = 1; positionCounter < sMessageScrool.length(); positionCounter++)
  {
    lcd.setCursor(0, y_cursor);
    lcd.print(sMessageScrool.substring(positionCounter, sMessageScrool.length()));
    lcd.print(" ");
    delay(shiftInterval);
  }

  lcd.clear();
  printMessageFix();

  delay(1000);

}

