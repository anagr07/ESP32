
const char* MQTT_BROKER_ADRESS = "192.168.1.150"; // La dirección IP (La calle)
const uint16_t MQTT_PORT = 1883;                  // El Puerto (La ventanilla)
const char* MQTT_CLIENT_NAME = "ESP32Client_1";   // El nombre del cliente (DNI del dispositivo)

WiFiClient espClient;             // Este es el "teléfono" (Capa TCP/IP)
PubSubClient mqttClient(espClient); // Este es el objeto para utilizar el protocolo MQTT

void SuscribeMqtt()
{
	mqttClient.subscribe("hello/world");
}

String payload;
void PublisMqtt(unsigned long data)
{
	payload = "";
	payload = String(data);
	mqttClient.publish("hello/world", (char*)payload.c_str()); // El "Topic" o etiqueta
}

String content = "";//Creo una variable vacía donde se añadirá cada letra del mensaje hasta completarlo. 

void OnMqttReceived(char* topic, byte* payload, unsigned int length) 
{
	// 1. Nos dice de dónde viene (topic)
  // 2. Nos da el contenido (payload)
  // 3. Nos dice cuánto mide (length)
	Serial.print("Received on ");
	Serial.print(topic);
	Serial.print(": ");

	content = "";	
	for (size_t i = 0; i < length; i++) {
		content.concat((char)payload[i]);// Reconstruimos el mensaje letra a letra
	}
	Serial.print(content);
	Serial.println();
}