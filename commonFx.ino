#include <Arduino.h>
void SplitS(String Str, String &Before, String Separ, String &After) {
  int p = Str.indexOf(Separ);
  Before = Str.substring(0, p);
  After = Str.substring(p + 1);
}
// Conversion des adresses IP suivant le coeur

String IP2String(unsigned long IP) {
  byte arr[4];
  arr[0] = IP & 0xFF;            // 0x78
  arr[1] = (IP >> 8) & 0xFF;     // 0x56
  arr[2] = (IP >> 16) & 0xFF;    // 0x34
  arr[3] = (IP >> 24) & 0xFF;    // 0x12
  for (int i = 0; i < 4; i++) {  //Pour eviter corruption données entre coeur 0 et coeur1 (arr en variable local)
    arrIP[i] = arr[i];           //Pour le WIFI au setup
  }
  return String(arr[3]) + "." + String(arr[2]) + "." + String(arr[1]) + "." + String(arr[0]);
}
unsigned long String2IP(String S) {
  unsigned long IP = 0;
  for (int i = 0; i < 3; i++) {
    int p = S.indexOf(".");
    String s = S.substring(0, p);
    S = S.substring(p + 1);
    IP += s.toInt();
    IP = IP * 256;
  }
  IP += S.toInt();
  return IP;
}

//Gestion couleurs
String ULtoHex(unsigned long x) {
  char buffer[15];
  ltoa(x, buffer, 16);
  String S = "000000" + String(buffer);
  int p = S.length();
  S = "#" + S.substring(p - 6);  //Format pour HTML color
  return S;
}
unsigned long ConvCouleur(String V) {  //Notation CSS en UL
  return strtoul(V.c_str(), NULL, 16);
}

//Telnet et Serial
//****************
String LastCommande="";
// --- Fonction de sortie partagée ---
void TelnetPrint(const String &message) {
  Serial.print(message);  // Sortie sur port série
  if (telnetClient && telnetClient.connected() && TelnetOn) {
    telnetClient.print(message);  // Sortie sur Telnet
  }
  TerminalPrint(message);
}
void TelnetPrintln(const String &message) {
  Serial.println(message);
  if (telnetClient && telnetClient.connected() && TelnetOn) {
    telnetClient.println(message);
  }
  String m = message + "\n";
  TerminalPrint(m);
}
// PORT SERIE ou TELNET
void LireSerial() {
  int inbyte;
  //Port Serie
  while (Serial.available() > 0) {
    inbyte = Serial.read();


    if ((inbyte == 10) || (inbyte == 13)) {
      DecodeSerial();
    } else {
      SerialIn += String(char(inbyte));
    }
  }
  //Telnet
  if (telnetClient && telnetClient.connected() && telnetClient.available() && TelnetOn) {
    inbyte = telnetClient.read();  // Lire caractère

    if ((inbyte == 10) || (inbyte == 13)) {  // Fin de ligne → commande complète
      DecodeSerial();
    } else {
      if (inbyte >= 32) {
        SerialIn += String(char(inbyte));  // Ajouter caractère au buffer
      }
    }
  }
}
void DecodeSerial() {
  String sw;
  String valeur = "";
  String Before="";
  String After="";
  int p;
  SerialIn.trim();
  if (SerialIn=="M") SerialIn=LastCommande;
  LastCommande=SerialIn;
  p = SerialIn.indexOf(":");
  if (p > 0) {
    sw = SerialIn.substring(0, p + 1);
    valeur = SerialIn.substring(p + 1);
    sw.trim();
    valeur.trim();
  } else {
    sw = SerialIn;
  }

  if (sw.indexOf("restart") >= 0) {
    ReseT("Restart");
  }
  if (sw.indexOf("ssid:") >= 0) {
    ssid = valeur;
    ModeReseau = 0;          // A priori
    dhcpOn = 1;              //Au cas ou l'on change de mapping des adresses LAN
    if (ESP32_Type == 10) {  //Carte Ethernet
      ESP32_Type = 0;
    }
    EcritureEnROM();
  }
  if (sw.indexOf("password:") >= 0) {
    password = valeur;
    EcritureEnROM();
  }
  if (sw.indexOf("ETH01") >= 0) {
    ESP32_Type = 10;
    EcritureEnROM();
  }
  if (sw.indexOf("dispPw") >= 0) {
    dispPw = !dispPw;
  }
  if (sw.indexOf("dispAct") >= 0) {
    dispAct = !dispAct;
  }

  if (sw.indexOf("P:") >= 0 || sw.indexOf("T:") >= 0) {
    if (sw.indexOf("T:") >= 0) {
      testTrame = valeur.toInt();
    }
    if (sw.indexOf("P:") >= 0) {
      testPulse = valeur.toInt();
    }
    if (testPulse > testTrame) testPulse = testTrame;
    TelnetPrintln("Rapport cyclique Pulse " + String(testPulse * 10) + " ms / Trame " + String(testTrame * 10) + " ms  : P=" + String(testPulse) + "  T=" + String(testTrame));
  }
  if (sw.indexOf("R:") >= 0) {
    if (valeur == "") {
      RetardVx = -1;
    } else {
      RetardVx = valeur.toInt();
    }
  }
  if (sw.indexOf("Offset:") >= 0) {  //Decalage mesure Puissance pour essais
    OffsetP = valeur.toInt();
  }
  if (sw.indexOf("partition") >= 0) {
    dumpPartitions();
  }
  if (sw.indexOf("dispGPIO:") >= 0) {
    SplitS(valeur, Before, "/", After);
    LookPin=Before.toInt();
    LookPeriode=After.toInt();

  }
  if ((sw.indexOf("H") >= 0 || sw.indexOf("?") >= 0) && p == -1) {
    MessageCommandes();
  }
  if (sw.indexOf("configuration") >= 0) {
    File file = LittleFS.open("/parametres.json", "r");
    String json = file.readString();  // lit tout le fichier
    file.close();
    JsonDocument conf;
    DeserializationError error = deserializeJson(conf, json);
    if (error) {
      TelnetPrint("Erreur de parsing de la configuration: ");
      TelnetPrintln(error.c_str());
      return;
    }
    String sortie;
    serializeJsonPretty(conf, sortie);
    TelnetPrintln(sortie);
  }
  if (SerialIn != "") TelnetPrintln(">>" + SerialIn);
  SerialIn = "";
}
// commandes disponibles par port serie ou Telnet
const char *helpSerial = R"====(
=======================================================================================================
Commandes pour configuration par le port série, Telnet ou la page Terminal.
Respectez les majuscules, la ponctuation et terminez par la touche 'Enter'

ssid:x        | Pour définir le nom xxx du Wi-Fi à utiliser
password:y    | Pour définir le mot de passe yyy du Wi-Fi
restart       | Pour redémarrer l'ESP32 sans appui sur le bouton EN
dispPw        | Pour afficher les mesures de puissance Pw
dispAct       | Pour afficher les ouvertures des actionneurs
dispGPIO:x/y  | Oscilloscope pour afficher l'état du GPIO x avec un échantillonnage de y microsecondes
ETH01         | Bascule sur la config Ethernet avec bus RMII et LAN8720
configuration | Pour afficher le fichier de configuration du routeur
T:x           | En mode Train de Sinus force la longeur de Trame. 
              | T:x = x*10ms, T:0 retourne en Train de sinus normal
P:y           | En mode Train de Sinus force la longueur des impulsions. 
              | P:y = y*10ms. P<=T . Evitez P impaire et Trame paire. 
R:x           | Affiche pour le Triac (x=0) ou les Relais (1,2..) , 
              | le Retard en% somme de| Propor | Intégral | Dérivé.
              | R: pour annuler 
partition     | Pour afficher la table de partition de la mémoire FLASH 
M             | Pour répéter la dernière commande
              |      
H ou ?        | pour avoir cette aide
=======================================================================================================
)====";


void MessageCommandes() {
  String M = helpSerial;
  String Before;
  while (M.indexOf("\n") >= 0) {
    SplitS(M, Before, "\n", M);
    TelnetPrintln(Before);
  }
}
void WebSocketSerial(String commande) {
  SerialIn = commande;
  DecodeSerial();
}
//*************
//* Test Pmax *
//*************
float PfloatMax(float Pin) {
  return constrain(Pin, float(-1.0F * PmaxReseau), float(PmaxReseau));
}

int PintMax(int Pin) {
  return constrain(Pin, int(-1 * PmaxReseau), int(PmaxReseau));
}
// Decodage URL
String urlDecode(const String &src) {
  String result;
  result.reserve(src.length());

  for (int i = 0; i < src.length(); i++) {
    char c = src[i];
    if (c == '%') {
      if (i + 2 < src.length()) {
        char hex[3] = { src[i + 1], src[i + 2], 0 };
        result += (char)strtol(hex, nullptr, 16);
        i += 2;
      }
    } else if (c == '+') {
      result += ' ';  // Le + représente un espace dans les URL
    } else {
      result += c;
    }
  }
  return result;
}

//*****************
// Reset contrôlé
//*****************
void ReseT(String MesSage) {

  TelnetPrintln(" Reset demandé " + MesSage);

  Record_Data(DateAMJ, MesSage, HeureCouranteDeci);

  // PhDV61 On sauvegarde ici les valeurs de compteurs à sauvegarder
  RecordEnergieEncours(DateAMJ);

  delay(4000);
  ESP.restart();
}

void dumpPartitions() {
  esp_partition_iterator_t it =
    esp_partition_find(ESP_PARTITION_TYPE_ANY,
                       ESP_PARTITION_SUBTYPE_ANY,
                       NULL);
  while (it != NULL) {
    const esp_partition_t *p = esp_partition_get(it);
    TelnetPrintln("Name:" + String(p->label) + "| Type:" + String(p->type) + "| Subtype:" + String(p->subtype) + "| Offset:" + String(p->address) + "| Size:" + String(p->size / 1024) + "kB");
    it = esp_partition_next(it);
  }

  esp_partition_iterator_release(it);
}
