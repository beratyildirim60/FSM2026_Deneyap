#include <LiquidCrystal_I2C.h>
#include <DHT11.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;

DHT11 dht11(D15);
const int gazSensor = A3;

int gazEsik = 1200;
const int buzPin = D14;
const int trig = D13;
const int echo = D12;
bool atSurface = false;
int sure = 0;

int msf = 0;

LiquidCrystal_I2C lcd(0x27, 16,2);

void setup() {
  Serial.begin(9600);
  SerialBT.begin("FSM_2026");
  pinMode(echo, INPUT);
  pinMode(trig, OUTPUT);
  pinMode(buzPin, OUTPUT);
  pinMode(D0, INPUT_PULLUP);
  digitalWrite(D0, LOW);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("FSM 2026");
}

void loop() {
  int gaz = analogRead(gazSensor);
  
  int sicaklik = dht11.readTemperature();
  
  int value = analogRead(A0);

  if(SerialBT.available()){
    String btVal = SerialBT.readStringUntil('\n');

    Serial.println("Gelen Komut: [" + btVal + "]");

    if (btVal == " "){
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Uygulamaya");
      lcd.setCursor(0, 1);
      lcd.print("Baglandi");
      delay(500);
    }


    btVal.trim();

    if (btVal == "check"){
      while (SerialBT.available() > 0 ){
        SerialBT.read();
      }
      ana();
    }

    if (btVal == "pompaAc"){
      pinMode(D0, OUTPUT);
    }
    else if (btVal == "pompaKapa"){
      pinMode(D0, INPUT_PULLUP);
    }
    if (btVal == "buzzerAc"){
      digitalWrite(buzPin, HIGH);
    }
    else if (btVal == "buzzerKapa"){
      digitalWrite(buzPin, LOW);
    }

    if (btVal[btVal.length()-1] == 'L'){
      btVal.remove(btVal.length() -1, 1);
      lcd.clear();
      lcd.setCursor(0,0);
      btVal.trim();
      btVal.remove(btVal.length(), 1);
      lcd.print(btVal);
      
      delay(500);

      for (int i = 0; i < btVal.length(); i++) {
        lcd.scrollDisplayLeft();
        delay(300); 
      }   
      lcd.clear();
    }


  }


  else{
    normal();
  }


}

void ana(){

  int gaz = analogRead(gazSensor);
  
  int sicaklik = dht11.readTemperature();
  
  int value = analogRead(A0);

  int nemYuzde = map(value, 0, 4095, 100, 0); 

  SerialBT.println("%"+ String(nemYuzde));

  SerialBT.println("C"+ String(sicaklik));

  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  sure = pulseIn(echo, HIGH);

  msf = sure * 0.034 / 2;

  SerialBT.println("M"+String(msf));
  
  if (msf > 7){
    atSurface = false;
    digitalWrite(buzPin, HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Kapsul Havada! ");
    delay(500);
    digitalWrite(buzPin, LOW);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Mevcut mesafe: ");
    lcd.setCursor(0,1);
    lcd.print(msf);
    lcd.setCursor(7,1);
    lcd.print("cm");

  }
  else if (msf <= 7 && gaz < gazEsik){
    atSurface = true;
    digitalWrite(buzPin, LOW);
  }

  

  if (gaz > gazEsik && atSurface == true){
    SerialBT.println("IgazVar");
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Ortamda zehirli");
    lcd.setCursor(0,1);
    lcd.print("gaz var!");
    digitalWrite(buzPin, HIGH);
    delay(500);
    
  }
  else{
    SerialBT.println("IgazYok");
    digitalWrite(buzPin, LOW);
    
  }

  if (value <= 3000 && gaz < gazEsik && atSurface == true){

    SerialBT.println("IpompaAcik");
    
    pinMode(D0, OUTPUT);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Su pompasi");
    lcd.setCursor(0,1);
    lcd.print("acik");
    delay(500);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Mevcut Sicaklik: ");
    lcd.setCursor(0,1);
    lcd.print(sicaklik);
    lcd.setCursor(3,1);
    lcd.print("*C");
    delay(500);
    if (gaz > gazEsik && atSurface == true){
      SerialBT.println("IgazVar");
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Ortamda zehirli");
      lcd.setCursor(0,1);
      lcd.print("gaz var!");
      digitalWrite(buzPin, HIGH);
      delay(500);
      
    }
    else{
      SerialBT.println("IgazYok");
      digitalWrite(buzPin, LOW);
      
    }

  }

  else if (value > 3000 && gaz < gazEsik && atSurface == true){

    SerialBT.println("IpompaKapali");

    pinMode(D0, INPUT_PULLUP);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Su pompasi");
    lcd.setCursor(0,1);
    lcd.print("kapali");
    delay(500);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Mevcut Sicaklik: ");
    lcd.setCursor(0,1);
    lcd.print(sicaklik);
    lcd.setCursor(3,1);
    lcd.print("*C");
    delay(500);
  }

}

void normal(){
  int gaz = analogRead(gazSensor);
  
  int sicaklik = dht11.readTemperature();

  int value = analogRead(A0);
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  sure = pulseIn(echo, HIGH);
  msf = sure * 0.034 / 2;
  if (msf > 7){
    atSurface = false;
    digitalWrite(buzPin, HIGH);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Kapsul Havada! ");
    delay(500);
    digitalWrite(buzPin, LOW);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Mevcut mesafe: ");
    lcd.setCursor(0,1);
    lcd.print(msf);
    lcd.setCursor(7,1);
    lcd.print("cm");
  }
  else if (msf <= 7 && gaz < gazEsik){
    atSurface = true;
    digitalWrite(buzPin, LOW);
  }
  if (gaz > gazEsik && atSurface == true){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Ortamda zehirli");
    lcd.setCursor(0,1);
    lcd.print("gaz var!");
    digitalWrite(buzPin, HIGH);
    delay(1000);
  }
  else{
    digitalWrite(buzPin, LOW);
  }
  if (value <= 3000 && gaz < gazEsik && atSurface == true){
    pinMode(D0, OUTPUT);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Su pompasi");
    lcd.setCursor(0,1);
    lcd.print("acik");
    delay(1000);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Mevcut Sicaklik: ");
    lcd.setCursor(0,1);
    lcd.print(sicaklik);
    lcd.setCursor(3,1);
    lcd.print("*C");
    delay(1000);
    if (gaz > gazEsik && atSurface == true){
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Ortamda zehirli");
      lcd.setCursor(0,1);
      lcd.print("gaz var!");
      digitalWrite(buzPin, HIGH);
      delay(1000);
    }
    else{
      digitalWrite(buzPin, LOW);
    }
  }

  else if (value > 3000 && gaz < gazEsik && atSurface == true){

    pinMode(D0, INPUT_PULLUP);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Su pompasi");
    lcd.setCursor(0,1);
    lcd.print("kapali");
    delay(1000);
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Mevcut Sicaklik: ");
    lcd.setCursor(0,1);
    lcd.print(sicaklik);
    lcd.setCursor(3,1);
    lcd.print("*C");
    delay(1000);
  } 
}
