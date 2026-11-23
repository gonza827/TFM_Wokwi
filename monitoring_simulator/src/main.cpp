
#include <Arduino.h>
#include <DHT.h>

// -------------------------------
// CONFIGURACION DE LOS SENSORES
// -------------------------------

#define DHTPIN 4
#define DHTTYPE DHT22

#define VOLTAGE_PIN 34
#define CURRENT_PIN 35

DHT dht(DHTPIN, DHTTYPE);

// -------------------------------
// PARAMETROS DE LA FUENTE
// -------------------------------

// Rangos representados por los potenciometros
const float MAX_VOLTAGE = 15.0;
const float MAX_CURRENT = 6.0;

const int ADC_MAX = 4095;

// Intervalo de adquisicion
const unsigned long SAMPLE_INTERVAL = 2000;

unsigned long previousMillis = 0;

// -------------------------------
// CONFIGURACION INICIAL
// -------------------------------

void setup() {

    Serial.begin(115200);

    dht.begin();

    analogReadResolution(12);

    Serial.println("==================================");
    Serial.println(" MONITORIZACION FUENTE AC/DC");
    Serial.println(" Tension nominal: 12 V");
    Serial.println(" Corriente nominal: 5 A");
    Serial.println(" Potencia nominal: 60 W");
    Serial.println("==================================");

    Serial.println("timestamp,voltage,current,temperature,humidity,power");

}

// -------------------------------
// ADQUISICION DE DATOS
// -------------------------------

void loop() {

    unsigned long currentMillis = millis();

    if (currentMillis - previousMillis >= SAMPLE_INTERVAL) {

        previousMillis = currentMillis;

        // Lectura de entradas analogicas
        int rawVoltage = analogRead(VOLTAGE_PIN);
        int rawCurrent = analogRead(CURRENT_PIN);

        // Conversion a magnitudes fisicas simuladas
        float voltage = rawVoltage * MAX_VOLTAGE / ADC_MAX;

        float current = rawCurrent * MAX_CURRENT / ADC_MAX;

        // Lectura de temperatura
        float temperature = dht.readTemperature();

        // Lectura de humedad
        float humidity = dht.readHumidity();

        // Comprobacion de lectura
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("ERROR: Lectura DHT22 incorrecta");
            return;
        }

        // Calculo de potencia
        float power = voltage * current;

        // Transmision de medidas
        Serial.print(currentMillis);
        Serial.print(",");
        Serial.print(voltage, 2);
        Serial.print(",");
        Serial.print(current, 2);
        Serial.print(",");
        Serial.print(temperature, 2);
        Serial.print(",");
        Serial.print(humidity, 2);
        Serial.print(",");
        Serial.println(power, 2);

    }
}
