#include <SPI.h>
#include <mcp_can.h>

#define CAN0_INT 2
MCP_CAN CAN0(53);  // CS sur la broche 53 (Arduino Mega)

// Définition des broches LED
const int ledAvantDroit = 2;
const int ledAvantGauche = 3;
const int ledArriereDroit = 4;
const int ledArriereGauche = 5;
const int ledClignotantDroit = 6;
const int ledClignotantGauche = 7;
const int ledEclairageInterieur = 8;
const int ledFeuxRecul = 9;
const int ledFrein = 10;

void eteindreTous() {
  digitalWrite(ledAvantDroit, LOW);
  digitalWrite(ledAvantGauche, LOW);
  digitalWrite(ledArriereDroit, LOW);
  digitalWrite(ledArriereGauche, LOW);
  digitalWrite(ledClignotantDroit, LOW);
  digitalWrite(ledClignotantGauche, LOW);
  digitalWrite(ledEclairageInterieur, LOW);
  digitalWrite(ledFeuxRecul, LOW);
  digitalWrite(ledFrein, LOW);
}

void clignoterLeds(int led1, int led2) {
  for (int i = 0; i < 5; i++) {
    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);
    delay(500);
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    delay(500);
  }
}

void setup() {
  Serial.begin(9600);

  // Initialisation du bus CAN
  if (CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_16MHZ) == CAN_OK)
    Serial.println("MCP2515 initialisé avec succès !");
  else {
    Serial.println("Erreur d'initialisation du MCP2515...");
    while (1);
  }

  CAN0.setMode(MCP_NORMAL);

  // Initialisation des broches en sortie
  pinMode(ledAvantDroit, OUTPUT);
  pinMode(ledAvantGauche, OUTPUT);
  pinMode(ledArriereDroit, OUTPUT);
  pinMode(ledArriereGauche, OUTPUT);
  pinMode(ledClignotantDroit, OUTPUT);
  pinMode(ledClignotantGauche, OUTPUT);
  pinMode(ledEclairageInterieur, OUTPUT);
  pinMode(ledFeuxRecul, OUTPUT);
  pinMode(ledFrein, OUTPUT);

  Serial.println("Récepteur prêt...");
}

void loop() {
  if (!digitalRead(CAN0_INT)) {
    long unsigned int rxId;
    byte len = 0;
    byte buf[8];

    // Lecture du message CAN
    CAN0.readMsgBuf(&rxId, &len, buf);

    // Reconstruire la commande en string à partir de buf[0..3]
    String command = "";
    for (int i = 0; i < 4; i++) {
      command += char(buf[i]);
    }

    Serial.print("Commande reçue : ");
    Serial.println(command);

    // Exécution des actions selon la commande
    if (command == "3000") {
      eteindreTous();
      Serial.println("Tous les voyants sont éteints");
    } else if (command == "3001") {
      digitalWrite(ledAvantDroit, HIGH);
      Serial.println("Voyant avant-droit allumé");
    } else if (command == "3002") {
      digitalWrite(ledAvantGauche, HIGH);
      Serial.println("Voyant avant-gauche allumé");
    } else if (command == "3003") {
      digitalWrite(ledArriereDroit, HIGH);
      Serial.println("Voyant arrière-droit allumé");
    } else if (command == "3004") {
      digitalWrite(ledArriereGauche, HIGH);
      Serial.println("Voyant arrière-gauche allumé");
    } else if (command == "3005") {
      Serial.println("Clignotement de tous les voyants");
      for (int i = 0; i < 5; i++) {
        digitalWrite(ledAvantDroit, HIGH);
        digitalWrite(ledAvantGauche, HIGH);
        digitalWrite(ledArriereDroit, HIGH);
        digitalWrite(ledArriereGauche, HIGH);
        delay(500);
        eteindreTous();
        delay(500);
      }
    } else if (command == "3006") {
      Serial.println("Clignotement droit activé");
      clignoterLeds(ledAvantDroit, ledArriereDroit);
    } else if (command == "3007") {
      Serial.println("Clignotement gauche activé");
      clignoterLeds(ledAvantGauche, ledArriereGauche);
    } else if (command == "3008") {
      Serial.println("Feux de détresse activés");
      for (int i = 0; i < 5; i++) {
        digitalWrite(ledClignotantDroit, HIGH);
        digitalWrite(ledClignotantGauche, HIGH);
        delay(500);
        digitalWrite(ledClignotantDroit, LOW);
        digitalWrite(ledClignotantGauche, LOW);
        delay(500);
      }
    } else {
      Serial.println("Commande non reconnue.");
    }
  }
}
