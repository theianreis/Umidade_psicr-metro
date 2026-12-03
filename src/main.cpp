
#include <Arduino.h>
#include <DHT.h>

#define PINO_DHT 2
#define TIPO_DHT DHT22

DHT dht(PINO_DHT, TIPO_DHT);

// Configuração temporal
const unsigned long intervalo = 5000;

unsigned long tempoInicial;
unsigned long tempoAnterior;

void setup()
{
  Serial.begin(9600);
  dht.begin();

  delay(2000);

  tempoInicial = millis();
  tempoAnterior = tempoInicial - intervalo;

  Serial.println(F("Iniciando ensaio experimental..."));
}

void loop()
{

  unsigned long tempoAtual = millis();

  if (tempoAtual - tempoAnterior >= intervalo)
  {

    tempoAnterior += intervalo;

    // Tempo decorrido em minutos
    float tempo_min = (tempoAtual - tempoInicial) / 60000.0;

    // Aquisição dos dados
    float umidade = dht.readHumidity();
    float temperaturaBulboSeco = dht.readTemperature();

    // Verificação de erros
    if (isnan(umidade) || isnan(temperaturaBulboSeco))
    {
      Serial.println(F("Erro na leitura do DHT22!"));
      return;
    }

    // Exibição dos resultados
    Serial.print(F("Tempo: "));
    Serial.print(tempo_min, 3);
    Serial.print(F(" min | Temperatura de Bulbo Seco: "));
    Serial.print(temperaturaBulboSeco, 2);
    Serial.print(F(" °C | Umidade Relativa: "));
    Serial.print(umidade, 2);
    Serial.println(F(" %"));
  }
}
