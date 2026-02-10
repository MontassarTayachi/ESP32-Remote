# Robot 4 Roues - ESP32 WROOM - Bluetooth & Capteur Ultrason

## 📋 Description
Robot à 4 roues avec ESP32 WROOM (Bluetooth intégré) et deux modes de fonctionnement :
- **Mode Manuel** : Contrôle via Bluetooth (smartphone)
- **Mode Auto** : Navigation autonome avec évitement d'obstacles

## 🔧 Matériel Requis

| Composant | Quantité |
|-----------|----------|
| ESP32 WROOM | 1 |
| Capteur Ultrason HC-SR04 | 1 |
| Driver Moteur L298N | 2 |
| Moteur DC | 4 |
| Châssis robot 4 roues | 1 |
| Batterie (7.4V-12V) | 1 |

**Note**: Pas besoin de module Bluetooth externe, l'ESP32 a le Bluetooth intégré!

## 🔌 Schéma de Câblage ESP32 WROOM

### Capteur Ultrason HC-SR04
| HC-SR04 | ESP32 |
|---------|-------|
| VCC | 5V (VIN) |
| GND | GND |
| TRIG | GPIO 5 |
| ECHO | GPIO 18 |

### Driver Moteur L298N #1 (Moteurs Avant)
| L298N | ESP32 | Moteurs |
|-------|-------|---------|
| IN1 | GPIO 13 | Moteur Avant Gauche |
| IN2 | GPIO 12 | Moteur Avant Gauche |
| IN3 | GPIO 27 | Moteur Avant Droit |
| IN4 | GPIO 26 | Moteur Avant Droit |
| ENA | GPIO 14 (PWM) | Vitesse Gauche |
| ENB | GPIO 25 (PWM) | Vitesse Droite |
| 12V | Batterie + | - |
| GND | Batterie - et ESP32 GND | - |

### Driver Moteur L298N #2 (Moteurs Arrière)
| L298N | ESP32 | Moteurs |
|-------|-------|---------|
| IN5 | GPIO 33 | Moteur Arrière Gauche |
| IN6 | GPIO 32 | Moteur Arrière Gauche |
| IN7 | GPIO 19 | Moteur Arrière Droit |
| IN8 | GPIO 21 | Moteur Arrière Droit |
| ENC | GPIO 23 (PWM) | Vitesse Gauche |
| END | GPIO 22 (PWM) | Vitesse Droite |

### Pinout ESP32 Utilisé
```
ESP32 WROOM Pinout:
┌─────────────────────────────┐
│           USB               │
├─────────────────────────────┤
│ 3V3          │         GND  │
│ EN           │         GPIO23 ──► ENC (PWM)
│ GPIO36 (VP)  │         GPIO22 ──► END (PWM)
│ GPIO39 (VN)  │         GPIO1  (TX)
│ GPIO34       │         GPIO3  (RX)
│ GPIO35       │         GPIO21 ──► IN8
│ GPIO32 ──► IN6         GPIO19 ──► IN7
│ GPIO33 ──► IN5         GPIO18 ──► ECHO
│ GPIO25 ──► ENB         GPIO5  ──► TRIG
│ GPIO26 ──► IN4         GPIO17
│ GPIO27 ──► IN3         GPIO16
│ GPIO14 ──► ENA         GPIO4
│ GPIO12 ──► IN2         GPIO2
│ GPIO13 ──► IN1         GPIO15
│ GND          │         GND  │
│ VIN (5V)     │         3V3  │
└─────────────────────────────┘
```

## 📱 Commandes Bluetooth

### Directions
| Commande | Action |
|----------|--------|
| `F` | Avancer |
| `B` | Reculer |
| `L` | Tourner à gauche |
| `R` | Tourner à droite |
| `G` | Avancer + Gauche |
| `I` | Avancer + Droite |
| `H` | Reculer + Gauche |
| `J` | Reculer + Droite |
| `S` | Stop |

### Modes
| Commande | Action |
|----------|--------|
| `A` | Activer Mode Auto |
| `M` | Activer Mode Manuel |

### Vitesse
| Commande | Vitesse |
|----------|---------|
| `1` - `9` | 100 - 255 |
| `0` | Stop |

## 📲 Applications Recommandées

Pour contrôler le robot, utilisez une de ces applications :

### Android
- **Serial Bluetooth Terminal** (Kai Morich) - Recommandé
- **Bluetooth RC Controller**
- **Arduino Bluetooth Controller**

### Configuration de l'app
1. Activer Bluetooth sur votre téléphone
2. Chercher l'appareil **"Robot_ESP32"**
3. Se connecter (pas de code PIN requis)
4. Ouvrir l'application
5. Configurer les boutons avec les commandes ci-dessous

## 🛠️ Installation Arduino IDE pour ESP32

1. Ouvrir Arduino IDE
2. Aller dans **Fichier > Préférences**
3. Ajouter cette URL dans "URL de gestionnaire de cartes":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Aller dans **Outils > Type de carte > Gestionnaire de cartes**
5. Chercher "ESP32" et installer **"ESP32 by Espressif Systems"**
6. Sélectionner **"ESP32 Dev Module"** comme carte

## 🔄 Fonctionnement Mode Auto

En mode automatique, le robot :
1. Avance en continu
2. Mesure la distance devant lui
3. Si obstacle < 30cm :
   - S'arrête
   - Recule légèrement
   - Regarde à droite et à gauche
   - Tourne vers la direction la plus libre
4. Reprend sa route

## ⚙️ Personnalisation

Dans le code, vous pouvez modifier :

```cpp
#define DISTANCE_OBSTACLE 30    // Distance détection (cm)
#define VITESSE_NORMALE 200     // Vitesse par défaut (0-255)
#define VITESSE_ROTATION 180    // Vitesse en rotation
```

## 🐛 Dépannage

| Problème | Solution |
|----------|----------|
| ESP32 non détecté | Installer driver CP2102/CH340 |
| Robot ne répond pas | Vérifier connexion Bluetooth |
| Moteurs ne tournent pas | Vérifier alimentation L298N |
| Robot va dans mauvaise direction | Inverser les fils du moteur |
| Capteur ultrason ne fonctionne pas | Vérifier câblage TRIG/ECHO |
| Erreur compilation Bluetooth | Vérifier que ESP32 board est installé |
| "Bluetooth not enabled" | Réinstaller le package ESP32 |

## 📐 Schéma de Montage

```
        [Capteur Ultrason]
              |||
    ┌─────────────────────┐
    │    ┌─────────┐      │
    │    │  ESP32  │      │
    │    │  WROOM  │      │
    │    └─────────┘      │
    │  (Bluetooth intégré)│
    │                     │
[M1]●─────────────────────●[M2]  (Avant)
    │     [L298N x2]      │
    │      Batterie       │
[M3]●─────────────────────●[M4]  (Arrière)
    │                     │
    └─────────────────────┘
```

## ⚡ Alimentation

- **ESP32**: 5V via USB ou régulateur
- **Moteurs**: 7.4V - 12V via L298N
- **Important**: Connecter tous les GND ensemble (ESP32 + L298N + Batterie)

## 📝 Licence
Projet open source - Libre d'utilisation et modification
