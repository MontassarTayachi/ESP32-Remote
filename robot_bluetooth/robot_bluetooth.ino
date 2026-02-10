/*
 * Robot 4 Roues - ESP32 WROOM - Contrôle Bluetooth + Capteur Ultrason
 * Mode Manuel (Bluetooth) et Mode Auto (Évitement d'obstacles)
 * 
 * Matériel requis:
 * - ESP32 WROOM
 * - Capteur Ultrason HC-SR04
 * - Driver Moteur L298N (x1) - Un seul pont H
 * - 4 Moteurs DC (connectés en parallèle: 2 gauche + 2 droite)
 * 
 * Note: ESP32 a le Bluetooth intégré, pas besoin de module externe!
 * Les 2 moteurs gauches sont connectés en parallèle sur le canal A
 * Les 2 moteurs droits sont connectés en parallèle sur le canal B
 */

#include "BluetoothSerial.h"

// Vérifier si Bluetooth est activé
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` and enable it
#endif

BluetoothSerial SerialBT;

// ==================== PINS CAPTEUR ULTRASON ====================
#define TRIG_PIN 5
#define ECHO_PIN 18

// ==================== PINS MOTEURS (1 seul L298N) ====================
// Canal A - Moteurs Gauches (avant + arrière en parallèle)
#define IN1 27
#define IN2 26
#define ENA 14  // PWM vitesse gauche

// Canal B - Moteurs Droits (avant + arrière en parallèle)
#define IN3 32
#define IN4 33
#define ENB 25  // PWM vitesse droite

// ==================== CONFIGURATION PWM ESP32 ====================
#define PWM_FREQ 5000      // Fréquence PWM 5kHz
#define PWM_RESOLUTION 8   // Résolution 8 bits (0-255)
#define PWM_CHANNEL_A 0    // Canal PWM pour moteurs gauches
#define PWM_CHANNEL_B 1    // Canal PWM pour moteurs droits

// ==================== CONSTANTES ====================
#define DISTANCE_OBSTACLE 30    // Distance minimale obstacle (cm)
#define VITESSE_NORMALE 200     // Vitesse normale (0-255)
#define VITESSE_LENTE 150       // Vitesse lente
#define VITESSE_ROTATION 180    // Vitesse de rotation

// ==================== VARIABLES ====================
char commande;
bool modeAuto = false;
int vitesse = VITESSE_NORMALE;

// ==================== SETUP ====================
void setup() {
  // Initialisation communication série (Debug)
  Serial.begin(115200);
  
  // Initialisation Bluetooth
  SerialBT.begin("Robot_ESP32"); // Nom du Bluetooth
  Serial.println("Bluetooth démarré! Appairez-vous avec 'Robot_ESP32'");
  
  // Configuration pins capteur ultrason
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Configuration pins moteurs (direction)
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Configuration PWM ESP32 avec LEDC (2 canaux seulement)
  ledcSetup(PWM_CHANNEL_A, PWM_FREQ, PWM_RESOLUTION);
  ledcSetup(PWM_CHANNEL_B, PWM_FREQ, PWM_RESOLUTION);
  
  ledcAttachPin(ENA, PWM_CHANNEL_A);
  ledcAttachPin(ENB, PWM_CHANNEL_B);
  
  // Arrêt initial
  arreter();
  
  Serial.println("Robot ESP32 prêt!");
  Serial.println("Commandes: F=Avancer, B=Reculer, L=Gauche, R=Droite, S=Stop");
  Serial.println("A=Mode Auto, M=Mode Manuel, 1-9=Vitesse");
  SerialBT.println("Robot connecté! Envoyez des commandes.");
}

// ==================== LOOP PRINCIPAL ====================
void loop() {
  // Lecture commande Bluetooth
  if (SerialBT.available() > 0) {
    commande = SerialBT.read();
    traiterCommande(commande);
  }
  
  // Lecture commande Serial (Debug USB)
  if (Serial.available() > 0) {
    commande = Serial.read();
    traiterCommande(commande);
  }
  
  // Mode automatique avec évitement d'obstacles
  if (modeAuto) {
    modeAutonome();
  }
}

// ==================== TRAITEMENT COMMANDES ====================
void traiterCommande(char cmd) {
  switch (cmd) {
    // Commandes de direction
    case 'F': case 'f':  // Avancer
      if (!modeAuto) avancer();
      break;
      
    case 'B': case 'b':  // Reculer
      if (!modeAuto) reculer();
      break;
      
    case 'L': case 'l':  // Tourner à gauche
      if (!modeAuto) tournerGauche();
      break;
      
    case 'R': case 'r':  // Tourner à droite
      if (!modeAuto) tournerDroite();
      break;
      
    case 'G': case 'g':  // Avancer + Gauche
      if (!modeAuto) avancerGauche();
      break;
      
    case 'I': case 'i':  // Avancer + Droite
      if (!modeAuto) avancerDroite();
      break;
      
    case 'H': case 'h':  // Reculer + Gauche
      if (!modeAuto) reculerGauche();
      break;
      
    case 'J': case 'j':  // Reculer + Droite
      if (!modeAuto) reculerDroite();
      break;
      
    case 'S': case 's':  // Stop
      arreter();
      break;
      
    // Changement de mode
    case 'A': case 'a':  // Mode Auto
      modeAuto = true;
      Serial.println("Mode AUTOMATIQUE activé");
      SerialBT.println("Mode AUTOMATIQUE activé");
      break;
      
    case 'M': case 'm':  // Mode Manuel
      modeAuto = false;
      arreter();
      Serial.println("Mode MANUEL activé");
      SerialBT.println("Mode MANUEL activé");
      break;
      
    // Réglage vitesse (1-9)
    case '1': vitesse = 100; break;
    case '2': vitesse = 120; break;
    case '3': vitesse = 140; break;
    case '4': vitesse = 160; break;
    case '5': vitesse = 180; break;
    case '6': vitesse = 200; break;
    case '7': vitesse = 220; break;
    case '8': vitesse = 240; break;
    case '9': vitesse = 255; break;
    case '0': vitesse = 0; arreter(); break;
  }
}

// ==================== FONCTIONS DE MOUVEMENT ====================
void avancer() {
  setVitesse(vitesse);
  // Moteurs gauches - avant
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  // Moteurs droits - avant (inversé)
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void reculer() {
  setVitesse(vitesse);
  // Moteurs gauches - arrière
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  // Moteurs droits - arrière (inversé)
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void tournerGauche() {
  setVitesse(VITESSE_ROTATION);
  // Moteurs gauches - arrière
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  // Moteurs droits - avant (inversé)
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void tournerDroite() {
  setVitesse(VITESSE_ROTATION);
  // Moteurs gauches - avant
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  // Moteurs droits - arrière (inversé)
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void avancerGauche() {
  ledcWrite(PWM_CHANNEL_A, vitesse / 2);  // Gauche lent
  ledcWrite(PWM_CHANNEL_B, vitesse);       // Droite rapide
  // Tous les moteurs en avant (droits inversés)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void avancerDroite() {
  ledcWrite(PWM_CHANNEL_A, vitesse);       // Gauche rapide
  ledcWrite(PWM_CHANNEL_B, vitesse / 2);  // Droite lent
  // Tous les moteurs en avant (droits inversés)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void reculerGauche() {
  ledcWrite(PWM_CHANNEL_A, vitesse / 2);  // Gauche lent
  ledcWrite(PWM_CHANNEL_B, vitesse);       // Droite rapide
  // Tous les moteurs en arrière (droits inversés)
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void reculerDroite() {
  ledcWrite(PWM_CHANNEL_A, vitesse);       // Gauche rapide
  ledcWrite(PWM_CHANNEL_B, vitesse / 2);  // Droite lent
  // Tous les moteurs en arrière (droits inversés)
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void arreter() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  setVitesse(0);
}

void setVitesse(int v) {
  ledcWrite(PWM_CHANNEL_A, v);
  ledcWrite(PWM_CHANNEL_B, v);
}

// ==================== CAPTEUR ULTRASON ====================
long mesureDistance() {
  // Envoi impulsion ultrason
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // Lecture de l'écho
  long duree = pulseIn(ECHO_PIN, HIGH, 30000); // Timeout 30ms
  
  // Calcul distance en cm
  long distance = duree * 0.034 / 2;
  
  // Si pas de réponse, retourner grande distance
  if (distance == 0) distance = 999;
  
  return distance;
}

// ==================== MODE AUTONOME ====================
void modeAutonome() {
  long distance = mesureDistance();
  
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");
  SerialBT.print("Distance: ");
  SerialBT.print(distance);
  SerialBT.println(" cm");
  
  if (distance > DISTANCE_OBSTACLE) {
    // Pas d'obstacle - avancer
    avancer();
  } else {
    // Obstacle détecté!
    Serial.println("Obstacle détecté!");
    SerialBT.println("Obstacle détecté!");
    
    // Arrêter
    arreter();
    delay(200);
    
    // Reculer un peu
    reculer();
    delay(400);
    arreter();
    delay(200);
    
    // Chercher une direction libre
    int directionLibre = chercherDirectionLibre();
    
    if (directionLibre == 1) {
      // Tourner à droite
      Serial.println("Tournant à droite...");
      tournerDroite();
      delay(400);
    } else {
      // Tourner à gauche
      Serial.println("Tournant à gauche...");
      tournerGauche();
      delay(400);
    }
    
    arreter();
    delay(100);
  }
  
  delay(50); // Petit délai pour stabilité
}

int chercherDirectionLibre() {
  // Regarder à droite
  tournerDroite();
  delay(300);
  arreter();
  delay(100);
  long distanceDroite = mesureDistance();
  
  // Revenir au centre
  tournerGauche();
  delay(300);
  arreter();
  delay(100);
  
  // Regarder à gauche
  tournerGauche();
  delay(300);
  arreter();
  delay(100);
  long distanceGauche = mesureDistance();
  
  // Revenir au centre
  tournerDroite();
  delay(300);
  arreter();
  delay(100);
  
  Serial.print("Distance Droite: ");
  Serial.print(distanceDroite);
  Serial.print(" | Distance Gauche: ");
  Serial.println(distanceGauche);
  
  // Retourner la direction avec plus d'espace
  if (distanceDroite > distanceGauche) {
    return 1; // Droite
  } else {
    return 0; // Gauche
  }
}
