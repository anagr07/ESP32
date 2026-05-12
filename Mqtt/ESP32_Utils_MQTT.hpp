
void InitMqtt() 
{
  mqttClient.setServer(MQTT_BROKER_ADRESS, MQTT_PORT); // "Este es el número al que vamos a llamar"
  mqttClient.setCallback(OnMqttReceived);             // "Si suena el teléfono, responde usando este protocolo"
}
/*
Aquí no estamos llamando todavía. Solo le decimos al ESP32: "Tu servidor es este" y "Cuando recibas un mensaje, 
usa la función OnMqttReceived que escribimos antes para procesarlo". 
*/

void ConnectMqtt()
{
  while (!mqttClient.connected()) // "Mientras no logre hablar con el Broker..."
  {
    if (mqttClient.connect(MQTT_CLIENT_NAME)) // "Intenta establecer la conexión TCP/IP"
    {
      SuscribeMqtt(); // "¡Genial! Ya que estamos conectados, suscríbeme a mis revistas"
    }
    else 
    {
      // "Si falla (error de red, IP mal...), espera 5 segundos y vuelve a marcar"
      delay(5000);
    }
  }
}
/*Fíjate que si la conexión tiene éxito, ejecuta SuscribeMqtt(). Esto es vital: cada vez que
 el teléfono se cuelga y se vuelve a descolgar, el Broker "olvida" quién eres, 
 así que hay que volver a decirle qué temas nos interesan.
*/

void HandleMqtt() // Esta función es la que vive dentro del loop() principal del ESP32. Se ejecuta miles de veces por segundo.
{
	if (!mqttClient.connected())
	{
		ConnectMqtt();
	}
	mqttClient.loop();
}