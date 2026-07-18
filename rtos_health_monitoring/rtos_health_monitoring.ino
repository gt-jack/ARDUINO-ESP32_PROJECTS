#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// DHT11
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Sensors
#define BODY_TEMP 35
#define PULSE_SENSOR 34

// Relays
#define RELAY_LIGHT 25
#define RELAY_FAN 26
#define RELAY_BUZZER 27

// UART VC02
#define RXD2 16
#define TXD2 17

// Variables
float roomTemp = 0;
float humidity = 0;
float bodyTemp = 0;

int heartRate = 0;

byte cmd;


// SENSOR TASK
void sensorTask(void * parameter)
{
  while (1)
  {
    roomTemp = dht.readTemperature();
    humidity = dht.readHumidity();

    // Automatic fan control
   /*  if (roomTemp >= 40)
    {
      digitalWrite(RELAY_FAN, LOW);
    }
    else
    {
      digitalWrite(RELAY_FAN, HIGH);
    }*/

    int rawTemp = analogRead(BODY_TEMP);
    bodyTemp = (rawTemp * 3.3 / 4095.0) * 100;

    int pulseValue = analogRead(PULSE_SENSOR);
    heartRate = map(pulseValue, 0, 4095, 60, 120);
    

    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

// DISPLAY TASK
void displayTask(void * parameter)
{
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  while (1)
  {
    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(WHITE);

    display.setCursor(0,0);
    display.println("SMART HEALTH MONITOR");

    display.drawLine(0,10,128,10,WHITE);

    display.setCursor(0,15);
    display.print("Room Temp : ");
    display.print(roomTemp);
    display.println(" C");

    display.setCursor(0,25);
    display.print("Humidity  : ");
    display.print(humidity);
    display.println(" %");

    display.setCursor(0,35);
    display.print("Body Temp : ");
    display.print(bodyTemp);
    display.println(" C");

    display.setCursor(0,45);
    display.print("Pulse     : ");
    display.print(heartRate);
    display.println(" BPM");

    display.display();

    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }
}


// VOICE CONTROL TASK
void voiceTask(void * parameter)
{
  while (1)
  {
    if (Serial2.available())
    {
      cmd = Serial2.read();
      Serial.println(cmd);

      if (cmd == 0xA0)
      {
        Serial.println("Light ON");
        digitalWrite(RELAY_LIGHT, LOW);
      }

      if (cmd == 0xA1)
      {
        Serial.println("Light OFF");
        digitalWrite(RELAY_LIGHT, HIGH);
      }

      if (cmd == 0xB0)
      {
        Serial.println("Fan ON");
        digitalWrite(RELAY_FAN, LOW);
      }

      if (cmd == 0xB1)
      {
        Serial.println("Fan OFF");
        digitalWrite(RELAY_FAN, HIGH);
      }

      if (cmd == 0xC0)
      {
        Serial.println("Emergency ON");
        digitalWrite(RELAY_BUZZER, LOW);
      }

      if (cmd == 0xC1)
      {
        Serial.println("Emergency OFF");
        digitalWrite(RELAY_BUZZER, HIGH);
      }
    }

    vTaskDelay(50 / portTICK_PERIOD_MS);
  }
}


void setup()
{
  Serial.begin(115200);

  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  pinMode(RELAY_LIGHT, OUTPUT);
  pinMode(RELAY_FAN, OUTPUT);
  pinMode(RELAY_BUZZER, OUTPUT);

  digitalWrite(RELAY_LIGHT, HIGH);
  digitalWrite(RELAY_FAN, HIGH);
  digitalWrite(RELAY_BUZZER, HIGH);

  dht.begin();

  Wire.begin(21,22);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  // RTOS TASKS
  xTaskCreatePinnedToCore(sensorTask,"Sensor Task",4096,NULL,1,NULL,1);
  xTaskCreatePinnedToCore(displayTask,"Display Task",4096,NULL,1,NULL,1);
  xTaskCreatePinnedToCore(voiceTask,"Voice Task",4096,NULL,1,NULL,1);
}

void loop()
{
}