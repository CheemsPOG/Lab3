#include <Adafruit_NeoPixel.h>
#include <DHT20.h>
#include <LiquidCrystal_I2C.h>;
#include <WiFi.h>               // For connecting to Wi-Fi
#include <AdafruitIO_WiFi.h>     // For Adafruit IO
#include <ESP32Servo.h>

/******************************* WIFI **************************************/
#define WIFI_SSID "RD-SEAI_2.4G"    
#define WIFI_PASS ""

/******************************* Adafruit IO *******************************/
#define IO_USERNAME "Jamwindow"
#define IO_KEY "YOUR_ADAFRUIT_IO_KEY_HERE"  // Replace with your actual key
AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASS);

// Declare feeds
AdafruitIO_Feed *NameFeed = io.feed("project-242.name");
AdafruitIO_Feed *ButtonFeed = io.feed("project-242.door");

DHT20 dht20;
LiquidCrystal_I2C lcd(0x21,16,2);
Adafruit_NeoPixel pixels5(4, P0_ADC, NEO_GRB + NEO_KHZ800);

Servo myservo;

bool ButtonFlag = false;
bool last_button = false;
String  Name = "";



void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  dht20.begin();
  lcd.begin();
  pixels5.begin();

  myservo.setPeriodHertz(100);    // standard 50 hz servo
	myservo.attach(P4, 500, 2400); // attaches the servo on pin P4 to the servo object

  // Connect to Adafruit IO
  Serial.print("Connecting to Adafruit IO...");
  io.connect();
  
  NameFeed->onMessage(handleMessageName);
  ButtonFeed->onMessage(handleMessageButton);
  // PicsFeed->onMessage(handleMessageSoilMoisture);

  // Wait for a connection
  while(io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println("Connected to Adafruit IO");
  
  // xTaskCreate(TaskIdentity, "Task Identity",2048, NULL, 2, NULL);
  xTaskCreate(TaskServor, "Task Servor",2048, NULL, 2, NULL);
  

  Serial.printf("Basic Multi Threading Arduino Example\n");
  // Now the task scheduler, which takes over control of scheduling individual tasks, is automatically started.
}

void loop() {
  io.run();
}

void handleMessageButton(AdafruitIO_Data *data) {
  Serial.print("Feed ButtonFeed received: ");
  Serial.println(data->value());


  if (strcmp(data->value(), "OFF") == 0) {  
    ButtonFlag = false;
  } else {  
    ButtonFlag = true;
  }
  delay(1000);
}

 void handleMessageName(AdafruitIO_Data *data) {

  Serial.print("Feed name received: ");
  Serial.println(data->value());


  Name = data->value();

  delay(2000);
 }


void TaskIdentity(void *pvParameters){
  while(1){
    if (Name == "Unknow"){
        pixels5.setPixelColor(0, pixels5.Color(255,0,0));
        pixels5.setPixelColor(1, pixels5.Color(255,0,0));
        pixels5.setPixelColor(2, pixels5.Color(255,0,0));
        pixels5.setPixelColor(3, pixels5.Color(255,0,0));
        pixels5.show();

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Error: Cannot");
        lcd.setCursor(0, 1);
        lcd.print("Detect face");
    }else {
        pixels5.setPixelColor(0, pixels5.Color(255,255,0));
        pixels5.setPixelColor(1, pixels5.Color(255,255,0));
        pixels5.setPixelColor(2, pixels5.Color(255,255,0));
        pixels5.setPixelColor(3, pixels5.Color(255,255,0));
        pixels5.show();

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Welcome Home");
        lcd.setCursor(0, 1);
        lcd.print(Name);
    }
    
    delay(2000);
  }
}

void TaskServor(void *pvParameters){
  while(1){

    if (ButtonFlag != last_button) {  // Detect state change
      if (ButtonFlag) {  // If button is ON
        for (int pos = 0; pos <= 150; pos++) {  
          myservo.write(pos);  
          delay(5);
        }
      } else {  // If button is OFF
        for (int pos = 150; pos >= 0; pos--) {  
          myservo.write(pos);  
          delay(5);
        }
      }
      last_button = ButtonFlag; // Update last state
    }
    myservo.release();
    delay(1000);

  }
}
// void TaskTemperatureHumidity(void *pvParameters){
//   while (1){
//     Serial.println("Task Temperature and Humidity");
//     dht20.read();
//     temperature = dht20.getTemperature();
//     humidity = dht20.getHumidity();
//     Serial.println(dht20.getTemperature());
//     Serial.println(dht20.getHumidity());

//     // Publish to Adafruit IO
//     temperatureFeed->save(temperature);
//     humidityFeed->save(humidity);

//     lcd.clear();
//     lcd.setCursor(0, 0);
//     lcd.print(dht20.getTemperature());
//     lcd.setCursor(0, 1);
//     lcd.print(dht20.getHumidity());

//     delay(5000);
//   }
// }

// void TaskSoilMoistureAndRelay(void *pvParameters){

//   while (1){
//     Serial.println("Task Soil Moisture and Relay");

//     Moisture_value = analogRead(Moisture_sensor); // Read the soil moisture sensor (A0)
//     Serial.println(Moisture_value);

//     // Publish to Adafruit IO
//     soilMoistureFeed->save(Moisture_value);

//     delay(5000);
//   }
// }