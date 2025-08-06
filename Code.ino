#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define DHTPIN 14       // Digital pin connected to DHT11
#define DHTTYPE DHT11   // DHT 11
#define RELAY_PIN 12     // Digital pin connected to relay

// Initialize DHT sensor
DHT dht(DHTPIN, DHTTYPE);

// Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Humidity control settings
float targetHumidity = 80.0;  // Set your desired humidity level (%)
float hysteresis = 5.0;       // Hysteresis to prevent rapid cycling

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // Start with humidifier off
  
  dht.begin();
  // Wire.begin(2, 1);
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Humidifier Ctrl");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
}

void loop() {
  // Wait a few seconds between measurements
  delay(2000);

  // Reading temperature or humidity takes about 250 milliseconds
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();  // Celsius

  // Check if any reads failed and exit early (to try again)
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    lcd.clear();
    lcd.print("Sensor Error!");
    return;
  }

  // Control humidifier based on humidity reading
  if (humidity < (targetHumidity - hysteresis/2)) {
    digitalWrite(RELAY_PIN, HIGH);  // Turn on humidifier
  } 
  else if (humidity > (targetHumidity + hysteresis/2)) {
    digitalWrite(RELAY_PIN, LOW);   // Turn off humidifier
  }

  // Display information on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("H:");
  lcd.print((int)humidity);
  lcd.print("%T:");
  lcd.print(temperature, 1);
  lcd.print((char)223);  // Degree symbol
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("Target:");
  lcd.print(targetHumidity,1);
  lcd.print("% ");
  lcd.print(digitalRead(RELAY_PIN) ? "ON " : "OFF");

  // Print to serial monitor for debugging
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C ");
  Serial.print("Humidifier: ");
  Serial.println(digitalRead(RELAY_PIN) ? "ON" : "OFF");
}
