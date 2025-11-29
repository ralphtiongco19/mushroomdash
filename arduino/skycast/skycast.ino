#include <WiFi.h>
#include <FirebaseESP32.h>
#include <DHT.h>

#define FIREBASE_HOST ""
#define FIREBASE_AUTH ""

// only use 2.4ghz
#define WIFI_SSID "your wifi ssid"
#define WIFI_PASSWORD "wifi pass"

// DHT22 sensor settings
#define DHTPIN 4        // Change this to the GPIO pin your DHT22 is connected to
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
WiFiClient wifiClient;
FirebaseData firebaseData;

void connectToWiFi()
{
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);
  }
  Serial.println("\nConnected to WiFi");
}

void setup()
{
  Serial.begin(115200);

  connectToWiFi();

  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);

  dht.begin(); // Initialize DHT22
}

void loop()
{
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  float pressure = 0; // DHT22 does not have pressure

  if (isnan(temperature) || isnan(humidity))
  {
    Serial.println("Failed to read data from DHT22 sensor");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C\t");
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  if (Firebase.ready())
  {
    Firebase.setFloat(firebaseData, "/temp", temperature);
    Firebase.setFloat(firebaseData, "/humid", humidity);
    Firebase.setFloat(firebaseData, "/pressure", pressure); // Will always be 0
  }
  else
  {
    Serial.println("Firebase not ready");
  }

  delay(5000);
}
