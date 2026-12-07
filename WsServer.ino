// ***************
// *  WEBSOCKET SERVER *
// ***************
#include <Arduino.h>
void InitWsServer() {
  wsTerminal.begin();
  wsTerminal.onEvent(WebSocketEvent);
}

void TerminalPrint(const char *message) {
  if (wsTerminal.connectedClients() > 0) {
    wsTerminal.broadcastTXT(message);
  }
}

void TerminalPrint(String message) {
  TerminalPrint(message.c_str());
}

void WebSocketEvent(uint8_t num,
                    WStype_t type,
                    uint8_t *payload,
                    size_t length) {


  switch (type) {

    case WStype_CONNECTED:
      Serial.printf("Client %u connecté\n", num);
      TerminalPrint("Terminal ESP32 connecté\n");
      MessageCommandes();
      break;

    case WStype_DISCONNECTED:
      Serial.printf("Client %u déconnecté\n", num);
      break;

    case WStype_TEXT:{
      //Serial.printf("Reçu : %s\n", payload);
      
      String m((char*)payload, length);
      WebSocketSerial(m);
      // Exemple : renvoyer le message
      //wsTerminal.sendTXT(num, payload, length);
      break;
      }
    default:
      break;
  }
}
