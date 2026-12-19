#include <mcp_can.h>
#include <SPI.h>

#define CAN0_INT 2
MCP_CAN CAN0(53);  // Pin CS = 53 sur Arduino Mega

#define ID_LIGHT  0x100  // Identifiant du message CAN

void setup() {
  Serial.begin(9600);

  // Initialisation du module CAN MCP2515
  if (CAN0.begin(MCP_ANY, CAN_500KBPS, MCP_16MHZ) == CAN_OK) {
    Serial.println("MCP2515 initialisé avec succès !");
  } else {
    Serial.println("Erreur d'initialisation du MCP2515...");
    while (1);
  }

  CAN0.setMode(MCP_NORMAL);  // Passage en mode normal
  Serial.println("Prêt à envoyer les commandes CAN...");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    // Vérifie si la commande est bien une séquence de 4 chiffres
    if (input.length() != 4 || !input.toInt()) {
      Serial.println("Commande non valide !");
      return;
    }

    // Conversion de la commande String "3001" -> tableau de bytes
    byte data[8] = {0};  // Initialiser à zéro
    for (int i = 0; i < 4; i++) {
      data[i] = input.charAt(i);
    }

    // Envoi du message sur le bus CAN
    byte sndStat = CAN0.sendMsgBuf(ID_LIGHT, 0, 8, data);

    if (sndStat == CAN_OK) {
      Serial.print("Commande envoyée : ");
      Serial.println(input);
    } else {
      Serial.println("Erreur d'envoi CAN !");
    }

    delay(100);  // Petite pause entre les messages
  }
}
