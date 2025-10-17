#include <LiquidCrystal_I2C.h>
#define BLYNK_TEMPLATE_ID "TMPL3NfqjO2b-"
#define BLYNK_TEMPLATE_NAME "SMART DOOR LOCK"
#define BLYNK_AUTH_TOKEN "EgwDVdf96Hubc3A2M_PX8Cuk_R1B-TzX"
#define BLYNK_PRINT Serial
#include<WiFi.h>
#include<WiFiClient.h>
#include <Blynk.h>
#include <LiquidCrystal_I2C.h>
#include <Key.h>
#include <Keypad.h>
#include <BlynkSimpleEsp32.h>
char auth[]=BLYNK_AUTH_TOKEN;
char ssid[]="Ganu";
char pass[]="123456789";
int led=2;
int relay=4;
const byte ROW_NUM=4;
const byte COLUMN_NUM=4;
char keys[ROW_NUM][COLUMN_NUM]={
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte pin_rows[ROW_NUM]={12,13,14,15};
byte pin_column[COLUMN_NUM]={18,19,23,4};
Keypad keypad = Keypad( makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM );
LiquidCrystal_I2C lcd(0x27,16,2);
int cursorColumn = 0;
const String password ="A04C3";
String input_password;
void setup(){
  pinMode(2,OUTPUT);
  pinMode(4,OUTPUT);
  Serial.begin(9600);
  input_password.reserve(32);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Welcome");
  lcd.clear();
  delay(1000);
  lcd.clear();
  if(keys) 
  {
    lcd.setCursor(cursorColumn,0);
    char key;  // Declare key before use
  // Assign the key value here based on your logic
    lcd.print(key);
    cursorColumn++;
    if(cursorColumn==17)
    {
      lcd.clear();
      cursorColumn=0;
    }   
   }
}
 void loop()
 {
  char key=keypad.getKey();
  if(key){
    Serial.println(key);
    lcd.print("*");
    if(key=='*'){
      input_password="";
    }else if(key=='#'){
if(password==input_password){
        Serial.println("The password is correct,ACESS GRANTED!");
        lcd.setCursor(2,0);
        lcd.print("ACESS GRANTED");
        delay(2000);
        lcd.clear();
        digitalWrite(2,HIGH);
        delay(5000);
        digitalWrite(2,LOW);
      }else{
        Serial.println("The password is incorrect ,ACESS DENIED!");
       lcd.setCursor(2, 0);  // Corrected function
 lcd.print("ACESS DENIED");
        delay(700);
        lcd.clear();
        lcd.print("Try Again");
        delay(1000);
        lcd.clear();
        cursorColumn=0;
      }
      input_password="A04C3";
    }else{
      input_password+=key;
    }
  }
Blynk.run();

 }
 BLYNK_WRITE(V1)
 {
  digitalWrite(2,param.asInt());
  //bulb and passing the data to output port D1
 }
 BLYNK_WRITE(V5)
{
  digitalWrite(4, param.asInt());  // Correct usage

  //bulb and passing the data to output port D1
 }
 
