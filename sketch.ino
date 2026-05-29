#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT22
#define POTPIN 34
#define RELAY_PIN 5     
#define LED_PIN 2       
#define SWITCH_PIN 4    

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); 

void setup() {
  Serial.begin(115200); 
  
  dht.begin();
  lcd.init();
  lcd.backlight();
  
  pinMode(RELAY_PIN, OUTPUT); 
  digitalWrite(RELAY_PIN, LOW); 
  
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  
  pinMode(SWITCH_PIN, INPUT_PULLUP); 
  
  lcd.setCursor(0, 0);
  lcd.print("AgriSafe Node");
  lcd.setCursor(0, 1);
  lcd.print("Sistem Hazir...");
  delay(2000);
  lcd.clear();
}

void loop() {
  int anahtarDurumu = digitalRead(SWITCH_PIN);

  if (anahtarDurumu == LOW) { 
    Serial.println("Kamera Aydinlatmasi ACILDI. Fotograf cekiliyor...");
    digitalWrite(LED_PIN, HIGH); 
    delay(500);                  
    digitalWrite(LED_PIN, LOW);  
    Serial.println("Yapay zeka analizi tamamlandi. Veriler okundu.");
    
    float nem = dht.readHumidity();
    float sicaklik = dht.readTemperature();
    int potDeger = analogRead(POTPIN);
    int eCO2 = map(potDeger, 0, 4095, 400, 2000);

    if (isnan(nem) || isnan(sicaklik)) {
      Serial.println("Sensorden veri okunamadi!");
      return;
    }

    bool fanDurumu = false;
    if (sicaklik > 28.0 || eCO2 > 800) {
      digitalWrite(RELAY_PIN, HIGH); 
      fanDurumu = true;
    } else {
      digitalWrite(RELAY_PIN, LOW);  
      fanDurumu = false;
    }

    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(sicaklik, 1);
    lcd.print("C ");
    lcd.print(fanDurumu ? "FAN:ON " : "FAN:OFF"); 

    lcd.setCursor(0, 1);
    lcd.print("Gaz:");
    lcd.print(eCO2);
    lcd.print(" ppm    "); 

    delay(2000); 

  } else { 
    digitalWrite(RELAY_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    
    lcd.setCursor(0, 0);
    lcd.print("Sistem BEKLEMEDE");
    lcd.setCursor(0, 1);
    lcd.print("Anahtari Acin   ");
    
    Serial.println("Sistem kapatildi. Anahtar acilana kadar bekleniyor...");
    delay(1000); 
  }
}