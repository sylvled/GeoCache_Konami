# 🎮 Konami Geocache

> Un geocache électronique interactif basé sur le célèbre **Konami Code**

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/Platform-ESP32-blue.svg)](https://www.espressif.com/en/products/socs/esp32)
[![Version](https://img.shields.io/badge/Version-7.0-green.svg)](https://github.com/sylvled/GeoCache_Konami)

---

## 📖 Table des Matières

- [Description](#-description)
- [Concept](#-concept)
- [Matériel](#-matériel)
- [Schéma de Câblage](#-schéma-de-câblage)
- [Installation](#-installation)
- [Utilisation](#-utilisation)
- [Architecture Logicielle](#-architecture-logicielle)
- [Mode Développeur](#-mode-développeur)
- [Contribuer](#-contribuer)
- [Licence](#-licence)

---

## 🎯 Description

Le **Konami Geocache** est un geocache électronique qui demande aux joueurs de reproduire la séquence du célèbre **Konami Code** en bougeant physiquement le boîtier :

```
↑ ↑ ↓ ↓ ← → ← → B A
```

Une fois le code validé, le joueur peut saisir son pseudo dans un **logbook électronique persistant** en inclinant le geocache pour faire défiler les lettres. Le logbook est consultable en mode lecture avec défilement gyroscopique.

---

## 🕹️ Concept

### Pour les Géocacheurs

1. **Découverte** : Vous trouvez le geocache sur le terrain
2. **Défi** : Un message vous indique qu'il faut "trouver le code"
3. **Résolution** : Après réflexion ou aide progressive, vous reproduisez le Konami Code
4. **Signature** : Vous signez le logbook électronique
5. **Lecture** : Vous consultez les précédents visiteurs (FTF, STF, etc.)

### Système d'Aide Progressive

- **0-5 min** : Aucune aide
- **5-10 min** : Affichage du numéro d'étape atteinte
- **10-15 min** : "Bougez selon le code"
- **15-20 min** : Instructions détaillées pour chaque mouvement

---

## 🔧 Matériel

### Composants Principaux

| Composant | Modèle | Quantité | Prix indicatif |
|-----------|--------|----------|----------------|
| **Microcontrôleur** | ESP32 WROOM / Node32S | 1 | ~5€ |
| **Écran OLED** | SSD1306 128x32 (I2C) | 1 | ~3€ |
| **Accéléromètre/Gyroscope** | MPU9250 / GY-9250 | 1 | ~5€ |
| **Horloge Temps Réel** | DS3231 RTC Module | 1 | ~2€ |
| **Boutons Tactiles** | GPIO Touch ESP32 | 2 | Intégré |
| **Batterie** | LiPo 3.7V ou 18650 | 1 | ~5€ |
| **Boîtier étanche** | Box plastique | 1 | ~10€ |

**Total** : ~30€

### Optionnel

- Module de charge TP4056
- Connecteur USB-C pour programmation
- LEDs de statut

---

## 🔌 Schéma de Câblage

### Connexions I2C

Tous les composants I2C partagent le même bus :

```
ESP32          Composants I2C
=====          ==============
GPIO 21 (SDA) ──┬── SSD1306 SDA
                ├── MPU9250 SDA
                └── DS3231 SDA

GPIO 22 (SCL) ──┬── SSD1306 SCL
                ├── MPU9250 SCL
                └── DS3231 SCL

3.3V ───────────┬── SSD1306 VCC
                ├── MPU9250 VCC
                └── DS3231 VCC

GND ────────────┬── SSD1306 GND
                ├── MPU9250 GND
                └── DS3231 GND
```

### Adresses I2C

- **SSD1306** : `0x3C` (par défaut)
- **MPU9250** : `0x69` (AD0 = HIGH) ou `0x68` (AD0 = LOW)
- **DS3231** : `0x68` (fixe)

> ⚠️ **Important** : Si conflit entre MPU9250 et DS3231, modifier l'adresse du MPU en changeant l'état de la broche AD0.

### Boutons

```
ESP32 GPIO 4 ───[ Touche A ]─── GND
ESP32 GPIO 15 ──[ Touche B ]─── GND
```

Les GPIO 4 et 15 de l'ESP32 supportent le **touch capacitif natif**, mais des boutons physiques fonctionnent également.

###Alimentation

```
     Batterie LiPo 3.7V
            │
            ├──[TP4056 Charge Module]
            │
            └──[ESP32 5V/3.3V]
                    │
                    └── Tous les composants 3.3V
```

---

## 📥 Installation

### 1. Prérequis

- **Arduino IDE** 1.8.x ou 2.x
- **Board Manager** : ESP32 by Espressif Systems
- **Bibliothèques** :
  - Adafruit GFX Library
  - Adafruit SSD1306
  - MPU9250_WE by Wolfgang Ewald
  - RTClib by Adafruit
  - SimpleFTPServer (ESP32)

### 2. Installation des Bibliothèques

```bash
# Via Arduino Library Manager
Arduino IDE > Outils > Gérer les bibliothèques...

Installer :
- Adafruit GFX Library
- Adafruit SSD1306
- MPU9250_WE
- RTClib
- SimpleFTPServer
```

### 3. Configuration Arduino IDE

```
Board: "ESP32 Dev Module"
Upload Speed: 115200
CPU Frequency: 240MHz
Flash Frequency: 80MHz
Flash Mode: QIO
Flash Size: 4MB (avec SPIFFS)
Partition Scheme: "Default 4MB with spiffs (1.2MB APP/1.5MB SPIFFS)"
```

### 4. Téléversement

1. Cloner le repository :
```bash
git clone https://github.com/sylvled/GeoCache_Konami.git
cd GeoCache_Konami/konamiv6
```

2. **Modifier `credentials.h`** avec vos identifiants WiFi

3. Ouvrir `konamiv6_refactored.ino` dans Arduino IDE

4. Compiler et téléverser

---

## 🎮 Utilisation

### Première Mise en Route

1. **Alimenter** le geocache
2. **Calibration automatique** de l'accéléromètre (5 secondes)
3. **Phase de bienvenue** : Lire les instructions

### Reproduire le Konami Code

| Étape | Mouvement | Description |
|-------|-----------|-------------|
| 1 | ↑ | Incliner **franchement vers le haut** |
| 2 | ↑ | Encore **vers le haut** |
| 3 | ↓ | Incliner **franchement vers le bas** |
| 4 | ↓ | Encore **vers le bas** |
| 5 | ← | Incliner **fortement à gauche** |
| 6 | → | Incliner **fortement à droite** |
| 7 | ← | Encore **à gauche** |
| 8 | → | Encore **à droite** |
| 9 | B | Appuyer sur le **bouton B** |
| 10 | A | Appuyer sur le **bouton A** |

> ⚠️ **Important** : Tout mouvement sur l'axe Y (rotation) annule le code !

### Saisir son Pseudo

1. **Incliner** pour faire défiler les lettres
2. **Bouton A** : Reculer d'un caractère
3. **Bouton B** : Avancer d'un caractère
4. Incliner jusqu'à **FIN** puis **Bouton B** pour valider

### Consulter le Logbook

1. **Incliner** le geocache pour faire défiler les entrées
2. Affichage de 2 entrées simultanées
3. **FTF** (First To Find) et **STF** (Second To Find) marqués

---

## 🏗️ Architecture Logicielle

### Structure des Fichiers

```
konamiv6/
├── konamiv6_refactored.ino    # Point d'entrée principal (110 lignes)
├── config.h                    # Configuration centralisée
├── credentials.h               # Credentials WiFi (à ne pas commit!)
│
├── Hardware Managers
│   ├── DisplayManager.h/cpp    # Gestion écran OLED
│   ├── AccelManager.h/cpp      # Gestion MPU9250 + moyenne glissante
│   ├── ButtonManager.h/cpp     # Gestion boutons tactiles
│   ├── StorageManager.h/cpp    # Gestion SPIFFS/CSV
│   └── RTCManager.h/cpp        # Gestion DS3231
│
├── Game Logic
│   ├── GameStateMachine.h/cpp  # Machine à états principale
│   ├── KonamiDetector.h/cpp    # Détection du code
│   ├── UsernameInput.h/cpp     # Saisie du pseudo
│   └── LogbookReader.h/cpp     # Lecture du logbook
│
└── Documentation
    ├── README.md               # Ce fichier
    ├── REFACTORING_PROPOSAL.md # Analyse de la refonte
    └── SCHEMATIC.md            # Schémas détaillés
```

### Machines à États

```
PHASE_WELCOME
    ↓
PHASE_KONAMI_CODE ←──┐
    ↓                │ (erreur)
PHASE_CONGRATULATIONS│
    ↓                │
PHASE_USERNAME_INPUT │
    ↓                │
PHASE_DATE_SELECTION │
    ↓                │
PHASE_SAVE_LOG       │
    ↓                │
PHASE_READ_LOGBOOK ──┘
    ↓
(boucle infinie ou extinction)
```

### Détection de Mouvements

**Moyenne Glissante Optimisée** (O(1)) :
- Buffer circulaire de 80 échantillons
- Seuil de déclenchement : 4500 unités
- Anti-rebond : 450ms par axe
- Zone morte gyroscopique : 4 degrés

**Algorithme** :
```cpp
somme = somme - buffer[index] + nouvelle_valeur
moyenne = somme / TAILLE_BUFFER
if (|valeur - moyenne| > SEUIL) {
    détection_mouvement();
}
```

---

## 🛠️ Mode Développeur

### Activation

Séquence secrète :
```
A A B B B B A B A B A B A
```

### Fonctionnalités

#### 1. **OTA (Over-The-Air Update)**

Mettre à jour le code WiFi :

```bash
Arduino IDE > Outils > Port > [Konami-Geocache at 192.168.x.x]
```

Téléverser normalement, le code passe en WiFi !

#### 2. **FTP Server**

Accéder aux fichiers SPIFFS :

```
Host: [IP affichée sur l'écran]
User: user
Password: password
Port: 21
```

Télécharger `data.csv` pour récupérer les logs !

#### 3. **Debug Accéléromètre**

Affichage temps réel des valeurs X, Y, Z toutes les 10 secondes.

---

## 📊 Format du Logbook

### Fichier CSV (`/data.csv`)

```csv
Date;Pseudo;Durée(s);Température;Heure;
11/12/2025;SYLVAIN;285;24.50;14:23:15;
11/12/2025;ALEX;420;25.10;16:45:32;
```

### Structure

| Champ | Type | Description |
|-------|------|-------------|
| `Date` | String | JJ/MM/AAAA |
| `Pseudo` | String | Max 20 caractères |
| `Durée` | Int | Temps de résolution en secondes |
| `Température` | Float | Température MPU9250 (°C) |
| `Heure` | String | HH:MM:SS |

---

## 🐛 Bugs Corrigés (v7.0)

Par rapport à la version 6 monolithique :

1. ✅ **Buffer overflow** dans `PositionUserName`
2. ✅ **Variables non initialisées** (`TimerX/Y/Z`)
3. ✅ **Fichier CSV jamais fermé** en Phase 7
4. ✅ **Débordement** dans parsing CSV
5. ✅ **Fall-through non documenté** dans switch
6. ✅ **Variables globales inutilisées**
7. ✅ **Magic numbers** remplacés par constantes
8. ✅ **Code mort** supprimé (GPS)
9. ✅ **Typos** corrigées
10. ✅ **Commentaires** mis à jour

---

## 🔐 Sécurité & Vie Privée

- **credentials.h** dans `.gitignore`
- Pas de données personnelles stockées
- Logbook local (pas de cloud)
- Mode FTP désactivé par défaut

---

## 🤝 Contribuer

Les contributions sont les bienvenues !

1. **Fork** le projet
2. Créer une **feature branch** (`git checkout -b feature/AmazingFeature`)
3. **Commit** les changements (`git commit -m 'Add AmazingFeature'`)
4. **Push** vers la branche (`git push origin feature/AmazingFeature`)
5. Ouvrir une **Pull Request**

### To-Do List

- [ ] Gestion extinction automatique (si décroché)
- [ ] Information batterie
- [ ] Notifications (Bluetooth/WiFi)
- [ ] Tests unitaires
- [ ] Mode nuit (extinction écran)
- [ ] Multi-langues

---

## 📜 Licence

MIT License

Copyright (c) 2025 Sylvain LED

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

[...]

---

## 🙏 Remerciements

- **Wolfgang Ewald** pour la librairie MPU9250_WE
- **Adafruit** pour les librairies GFX et SSD1306
- **Konami** pour le code légendaire
- La **communauté Geocaching** pour l'inspiration

---

## 📞 Contact

**Sylvain LED**
- GitHub: [@sylvled](https://github.com/sylvled)
- Project Link: [GeoCache_Konami](https://github.com/sylvled/GeoCache_Konami)

---

## ⭐ Si vous aimez ce projet

N'hésitez pas à :
- ⭐ **Star** le repository
- 🐛 **Reporter** des bugs
- 💡 **Proposer** des améliorations
- 📸 **Partager** vos réalisations !

---

**Happy Geocaching! 🎮🗺️**
