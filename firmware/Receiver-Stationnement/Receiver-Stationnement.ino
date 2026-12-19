#include <mcp_can.h>
#include <SPI.h>

// Définition des composants
const int ledCapteur1 = 8;
const int ledCapteur2 = 6;
const int trigCapteur1 = 7;
const int echoCapteur1 = 3;
const int trigCapteur2 = 4;
const int echoCapteur2 = 5;

#define CAN0_INT 2
MCP_CAN CAN0(53);  // CS pin 53 pour Arduino Mega

// CAN
long unsigned int rxId;
unsigned char len = 0;
unsigned char rxBuf[8];
const int ID_Master = 0x100; // L'ID du maître

// État
int distanceMinimale = 20;
bool capteurAvantActif = true;
bool capteurArriereActif = true;

void setup() {
  Serial.begin(9600);

  pinMode(ledCapteur1, OUTPUT);
  pinMode(ledCapteur2, OUTPUT);
  pinMode(trigCapteur1, OUTPUT);
  pinMode(echoCapteur1, INPUT);
  pinMode(trigCapteur2, OUTPUT);
  pinMode(echoCapteur2, INPUT);

  // Initialisation CAN
  if (CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_16MHZ) == CAN_OK)
    Serial.println("CAN OK");
  else
    Serial.println("Erreur CAN");

  CAN0.setMode(MCP_NORMAL);
  pinMode(CAN0_INT, INPUT);

  Serial.println("Récepteur prêt.");
}

long mesurerDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duree = pulseIn(echoPin, HIGH, 30000); // timeout 30ms
  if (duree == 0) return 999;

  long distance = duree * 0.034 / 2;
  return distance;
}

void verifierDistances() {
  if (capteurAvantActif) {
    long d1 = mesurerDistance(trigCapteur1, echoCapteur1);
    Serial.print("Capteur AVANT: ");
    Serial.print(d1);
    Serial.print(" cm | ");
    digitalWrite(ledCapteur1, d1 <= distanceMinimale ? HIGH : LOW);
  } else {
    digitalWrite(ledCapteur1, LOW);
    Serial.print("Capteur AVANT désactivé | ");
  }

  if (capteurArriereActif) {
    long d2 = mesurerDistance(trigCapteur2, echoCapteur2);
    Serial.print("Capteur ARRIÈRE: ");
    Serial.print(d2);
    Serial.print(" cm | ");
    digitalWrite(ledCapteur2, d2 <= distanceMinimale ? HIGH : LOW);
  } else {
    digitalWrite(ledCapteur2, LOW);
    Serial.print("Capteur ARRIÈRE désactivé | ");
  }

  Serial.print("Seuil: ");
  Serial.print(distanceMinimale);
  Serial.println(" cm");
}

void loop() {
  if (!digitalRead(CAN0_INT)) {
    CAN0.readMsgBuf(&rxId, &len, rxBuf);

    if (rxId == ID_Master) {
      // Extraire la commande en texte "3010" par exemple
      char commande[5] = {0};
      for (int i = 0; i < 4; i++) {
        commande[i] = (char)rxBuf[i];
      }
      int cmd = atoi(commande);

      switch (cmd) {
        case 3010:
          capteurAvantActif = false;
          capteurArriereActif = false;
          Serial.println("Commande 3010 : Tous les capteurs désactivés.");
          break;

        case 3011:
          capteurAvantActif = true;
          capteurArriereActif = false;
          Serial.println("Commande 3011 : Capteur AVANT activé.");
          break;

        case 3012:
          capteurAvantActif = false;
          capteurArriereActif = true;
          Serial.println("Commande 3012 : Capteur ARRIÈRE activé.");
          break;

        case 3013:
          capteurAvantActif = true;
          capteurArriereActif = true;
          Serial.println("Commande 3013 : Les deux capteurs activés.");
          break;

        default:
          if (cmd >= 10 && cmd <= 100) {
            distanceMinimale = cmd;
            Serial.print("Distance minimale modifiée à ");
            Serial.print(distanceMinimale);
            Serial.println(" cm.");
          } else {
            Serial.print("Commande inconnue : ");
            Serial.println(cmd);
          }
          break;
      }
    }
  }

  verifierDistances();
  delay(400);
}
