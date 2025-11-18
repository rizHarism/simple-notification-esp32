#include "WiFi.h"
#include <PubSubClient.h>
#include <WiFiClientSecure.h>

const int led = 25;

// WiFi Credentials
const char *ssid = "Life is a big joke";
const char *password = "#perjalanan";

// MQTT Credentials (HiveMQ with TLS)
const char *mqtt_server = "0e08b402058749c19d1886bcc23c4167.s1.eu.hivemq.cloud";
const int mqtt_port = 8883;                       // TLS port
const char *mqtt_client_id = "esp32-subscriber-"; // Akan ditambah random number
const char *mqtt_username = "midtransapi";
const char *mqtt_password = "1Sampai8";

// Topic untuk subscribe
const char *topic_subscribe = "mqtt-unisba";

// Root CA certificate for HiveMQ
const char *root_ca =
    "-----BEGIN CERTIFICATE-----\n"
    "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\n"
    "-----END CERTIFICATE-----\n";

WiFiClientSecure espClient;
PubSubClient client(espClient);

void connectToWiFi()
{
    Serial.println();
    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED)
    {
        digitalWrite(led, HIGH);
        delay(250);
        Serial.print(".");
        digitalWrite(led, LOW);
        delay(250);
    }

    Serial.println();
    Serial.println("WiFi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
}

void callback(char *topic, byte *payload, unsigned int length)
{
    Serial.print("Topik yang diikuti: ");
    Serial.println(topic);

    String message;
    for (int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    Serial.print("Pesan: ");
    Serial.println(message);

    // Control LED Jika payment success
    if (message.indexOf("success") > -1)
    {
        Serial.println("Menghidupkan LED");
        for (int i = 0; i < 70; i++)
        {
            digitalWrite(led, HIGH);
            delay(100);
            digitalWrite(led, LOW);
            delay(100);
            client.loop();
        }
    }
}

void connectToMQTT()
{
    Serial.println("Koneksi ke MQTT dengan TLS..");

    // Set root CA certificate
    espClient.setCACert(root_ca);

    client.setServer(mqtt_server, mqtt_port);
    client.setCallback(callback);

    // Generate unique client ID
    String clientId = String(mqtt_client_id) + String(random(0xffff), HEX);

    while (!client.connected())
    {
        Serial.print("Koneksi..... ");

        if (client.connect(clientId.c_str(), mqtt_username, mqtt_password))
        {
            Serial.println("Koneksi MQTT Berhasil!");

            // Subscribe ke topic

            // Indikator led ketika success terhubung dengan HiveMQ
            for (int i = 0; i < 3; i++)
            {
                digitalWrite(led, HIGH);
                delay(100);
                digitalWrite(led, LOW);
                delay(100);
            }
        }
        else
        {
            Serial.print("Koneksi MQTT gagal, :");
            Serial.print(client.state());
            Serial.println(" Mencoba lagi dalam 1 detik");

            // IndikatorLED error indication
            for (int i = 0; i < 5; i++)
            {
                digitalWrite(led, HIGH);
                delay(100);
                digitalWrite(led, LOW);
                delay(100);
            }
            delay(1000);
        }
    }

    if (client.subscribe(topic_subscribe, 1))
    {
        Serial.println("Subscribe topic: " + String(topic_subscribe));
        Serial.println("Siap menerima pesan!");
    }
    else
    {
        Serial.println("Gagal Subscibe!");
    }
}

void setup()
{
    pinMode(led, OUTPUT);
    Serial.begin(115200);

    // Initialize random seed
    randomSeed(analogRead(0));

    Serial.println("ESP32 MQTT START...");

    connectToWiFi();
    connectToMQTT();

    Serial.println("Setup Selesai! Menunggu pesan masuk...");
}

void loop()
{
    // Maintain MQTT connection
    if (!client.connected())
    {
        Serial.println("MQTT koneksi terputus! Koneksi ulang...");
        connectToMQTT();
    }
    client.loop();

    delay(100);
}