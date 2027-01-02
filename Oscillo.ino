//Aquisition rapide
#include "soc/gpio_struct.h"

#define NB_ECHANTILLONS 200

uint8_t Oscillo[NB_ECHANTILLONS];
uint8_t LookPin;
uint16_t LookPeriode = 0;

// Lecture directe du niveau physique du GPIO
uint8_t LireGPIOrapide(uint8_t pin) {

  if (pin < 32)
    return (GPIO.in >> pin) & 1;

  else if (pin < 40)
    return (GPIO.in1.val >> (pin - 32)) & 1;

  return 0;
}

//Capture etat GPIO
bool CaptureRapide(uint8_t pin, uint16_t periodeUs = 2) {
  // Acquisition
  uint32_t prochain = micros();
  for (int i = 0; i < NB_ECHANTILLONS; i++) {
    while ((int32_t)(micros() - prochain) < 0);
    Oscillo[i] = LireGPIOrapide(pin);
    prochain += periodeUs;
  }
  return true;
}

 
void EnvoieOscillo() {

  String resultat;
  resultat.reserve(NB_ECHANTILLONS *3+10);
  for (int i = 0; i < NB_ECHANTILLONS; i++) {
    resultat += Oscillo[i] ? "█" : "_";
  }
  TelnetPrintln(resultat);
  resultat="";
  String VinBlanc="\u00B5s.......................";
  if (LookPeriode>=1000){
    VinBlanc="ms........................";
    LookPeriode=LookPeriode/1000;
  }
  for (int i = 0; i < NB_ECHANTILLONS; i=i+20) {
    String N="|" + String(i*LookPeriode)+VinBlanc;
    resultat += N.substring(0,20);
  }
  TelnetPrintln(resultat);
}

void handleOscillo() {
  if (LookPeriode > 0) {
    if (LookPeriode>20000) LookPeriode=20000;
    TelnetPrintln("Lancement capture GPIO : "+ String(LookPin)+ "  Echantillonnage : " + String(LookPeriode) +" \u00B5s");
    TelnetPrintln("(Attention, les captures perturbent le fonctionnement du routeur)");
    if (CaptureRapide(LookPin, LookPeriode)) {
      EnvoieOscillo();
    } else {
      TelnetPrintln("Erreur Oscillo");
    }
    LookPeriode = 0;
  } 
}