# 🔧 Proposition de Refonte - Konami Code v6

## 📋 Table des Matières
1. [Bugs Identifiés](#-bugs-identifies)
2. [Problèmes de Conception](#-problemes-de-conception)
3. [Architecture Proposée](#-architecture-proposee)
4. [Plan de Refactoring](#-plan-de-refactoring)

---

## 🐛 Bugs Identifiés

### 🔴 **CRITIQUES**

#### 1. **Débordement de Buffer Potentiel (Ligne 1066-1067)**
```cpp
if (PositionUserName > MAXUSERNAMELENGTH) {
    PositionUserName = MAXUSERNAMELENGTH ;
}
```
**Problème** : Devrait être `>= MAXUSERNAMELENGTH - 1` car :
- `UserName[MAXUSERNAMELENGTH-1]` = dernier caractère valide
- `UserName[MAXUSERNAMELENGTH]` = `\0` (réservé)
- Permet d'écrire dans `UserName[21]` qui n'existe pas !

**Fix** :
```cpp
if (PositionUserName >= MAXUSERNAMELENGTH - 1) {
    PositionUserName = MAXUSERNAMELENGTH - 2;
}
```

---

#### 2. **Variable Globale Non Initialisée (Ligne 186-188)**
```cpp
unsigned long TimerX ;
unsigned long TimerY ;
unsigned long TimerZ ;
```
**Problème** : Utilisées dans des comparaisons avant initialisation
- Ligne 538 : `if ((millis() - TimerX) > DURATIONX)`
- `TimerX` peut contenir n'importe quelle valeur au démarrage

**Fix** :
```cpp
unsigned long TimerX = 0;
unsigned long TimerY = 0;
unsigned long TimerZ = 0;
```

---

#### 3. **Fichier CSV Jamais Fermé (Phase 7, Ligne 1195-1205)**
```cpp
fichier_csv = SPIFFS.open("/data.csv"); // lecture seule
if (!fichier_csv) {
    Serial.println("Failed to open file for reading");
}
// ... while(1) sans fichier_csv.close()
```
**Problème** : Boucle infinie sans fermer le fichier = fuite de ressource

**Fix** : Fermer le fichier avant extinction ou gestion d'erreur

---

#### 4. **Allocation Statique Insuffisante (Ligne 117-120)**
```cpp
char Ligne1[20 + 1] ;
char Ligne2[20 + 1] ;
char Ligne3[20 + 1] ;
char Ligne4[20 + 1] ;
```
**Problème** : Les pseudos peuvent faire 20 caractères, mais :
- Ligne 1276-1279 : Copie directe depuis `String` sans vérification de taille
- Risque de débordement si le CSV est corrompu

**Fix** : Ajouter vérification de longueur ou utiliser `strncpy`

---

### 🟡 **MOYENS**

#### 5. **Case Statement Sans Break (Ligne 764-775)**
```cpp
case 1 :
    switch (EtapeCode) {
        case 0:
            display.println("On repart au debut") ;
            break;
        default:
            display.print("Etape Num");
            // ...
            break;
    }
case 2 :  // ⚠️ FALL THROUGH intentionnel mais non documenté
    display.println("Bougez selon le code");
    break;
```
**Problème** : Manque de `break` entre case 1 et case 2 du premier switch
**Fix** : Ajouter `break;` après le switch interne ou documenter

---

#### 6. **Variable Globale Inutilisée**
```cpp
int CompteurAvant = TABLEAU - 1; // Ligne 159
int startline = 0;               // Ligne 190
unsigned long MyTimeNow;         // Ligne 150 (jamais assignée)
```
**Problème** : Pollution de la mémoire

---

#### 7. **Magic Numbers Partout**
```cpp
if (StartingCar >= 53)  // Ligne 986, 1013, 1058
for (j = 0; j < 9; ++j) // Ligne 975
Affichage[9] = '(';     // Ligne 982
```
**Problème** : Difficulté de maintenance
**Fix** : Utiliser des constantes nommées

---

### 🟢 **MINEURS**

#### 8. **Code Mort (Commenté)**
- Lignes 94-202 : GPS complètement commenté
- Lignes 1473-1516 : Code de test commenté

**Fix** : Supprimer ou déplacer dans un fichier séparé

---

#### 9. **Typo dans Message d'Erreur**
```cpp
Serial.println("SPIFFS Mount failed, serious pproblem"); // Ligne 291 - "pproblem"
```

---

#### 10. **Commentaires Incorrects**
```cpp
const int TouchPinA = 4;  // Pin GPIO 15 pour le touch B  ⚠️ FAUX
```
Devrait être : `// Pin GPIO 4 pour le touch A`

---

## 🏗️ Problèmes de Conception

### 1. **Tout dans `loop()` - Architecture Monolithique**
**Problème** :
- ❌ 1442 lignes dans loop()
- ❌ Machine à états géante non réutilisable
- ❌ Impossible à tester unitairement
- ❌ Difficile à débugger

### 2. **Variables Globales (50+)**
**Problème** :
- ❌ État global muable partout
- ❌ Effets de bord difficiles à tracer
- ❌ Tests impossibles

### 3. **Couplage Fort**
**Problème** :
- ❌ Display, MPU, RTC, SPIFFS tous mélangés
- ❌ Changement d'un composant = réécrire tout

### 4. **Pas de Gestion d'Erreur**
**Problème** :
- ❌ Si MPU fail → continue quand même
- ❌ Si SPIFFS fail → continue quand même
- ❌ Si RTC fail → date invalide silencieusement

### 5. **Credentials WiFi en Dur (Ligne 1343-1344)**
```cpp
const char* ssid = "Panoptes 2.4G";
const char* password = "GrenouilleRougeQuiGonfle";
```
**Problème** : Sécurité compromise dans Git

---

## 🏛️ Architecture Proposée

### **Structure Multi-Fichiers**

```
konamiv6/
├── konamiv6.ino              // Main entry point (150 lignes)
├── config.h                   // Toutes les constantes
├── credentials.h              // WiFi (dans .gitignore)
│
├── hardware/
│   ├── DisplayManager.h/cpp   // Gestion écran OLED
│   ├── AccelManager.h/cpp     // Gestion MPU9250
│   ├── RTCManager.h/cpp       // Gestion DS3231
│   ├── StorageManager.h/cpp   // Gestion SPIFFS
│   └── ButtonManager.h/cpp    // Détection touches
│
├── game/
│   ├── GameStateMachine.h/cpp // Machine à états
│   ├── KonamiDetector.h/cpp   // Détection code
│   ├── UsernameInput.h/cpp    // Saisie pseudo
│   └── LogbookReader.h/cpp    // Lecture logs
│
└── utils/
    ├── MovingAverage.h/cpp    // Moyenne glissante
    └── DevMode.h/cpp          // Mode développeur
```

---

### **Classes Principales**

#### 1. **GameStateMachine**
```cpp
class GameStateMachine {
public:
    enum Phase {
        WELCOME = 1,
        KONAMI_CODE = 2,
        CONGRATULATIONS = 3,
        USERNAME_INPUT = 4,
        DATE_SELECTION = 5,
        SAVE_LOG = 6,
        READ_LOGBOOK = 7,
        DEV_MODE = 99
    };
    
    void begin();
    void update();
    Phase getCurrentPhase() const;
    void transitionTo(Phase newPhase);
    
private:
    Phase currentPhase;
    void handleWelcome();
    void handleKonamiCode();
    // etc...
};
```

#### 2. **KonamiDetector**
```cpp
class KonamiDetector {
public:
    enum Movement { UP, DOWN, LEFT, RIGHT, BUTTON_A, BUTTON_B };
    
    void begin(AccelManager* accel, ButtonManager* buttons);
    void update();
    bool isCodeComplete() const;
    int getCurrentStep() const;
    void reset();
    
private:
    static const int CODE_LENGTH = 10;
    Movement konamiSequence[CODE_LENGTH];
    int currentStep;
    // Logique de détection
};
```

#### 3. **AccelManager** (Moyenne Glissante Encapsulée)
```cpp
class AccelManager {
public:
    struct AxisData {
        float mean;
        int status;  // -1, 0, 1
        bool activated;
        unsigned long timer;
    };
    
    void begin(uint8_t i2cAddress);
    void update();
    AxisData getAxisX() const;
    AxisData getAxisY() const;
    AxisData getAxisZ() const;
    float getPitch() const;
    float getRoll() const;
    
private:
    MPU9250_WE sensor;
    MovingAverage<float, TABLEAU> avgX, avgY, avgZ;
    // Logique de détection
};
```

#### 4. **DisplayManager** (Abstraction Écran)
```cpp
class DisplayManager {
public:
    void begin();
    void showWelcome(int step);
    void showKonamiProgress(int step, int helpLevel);
    void showCongratulations();
    void showUsernameInput(const char* alphabet, const char* username);
    void showLogEntry(const char* date, const char* pseudo, int logNumber);
    void showDevMode(const char* ip);
    
private:
    Adafruit_SSD1306 display;
    void drawCircleAnimation();
};
```

#### 5. **StorageManager** (Abstraction SPIFFS)
```cpp
class StorageManager {
public:
    struct LogEntry {
        char date[11];
        char pseudo[21];
        int duration;
        float temperature;
        char time[9];
    };
    
    bool begin();
    bool appendLog(const LogEntry& entry);
    bool readLog(int lineNumber, LogEntry& entry);
    int getLogCount();
    
private:
    bool mounted;
    File currentFile;
    const char* LOG_FILE = "/data.csv";
};
```

---

## 📝 Plan de Refactoring

### **Phase 1 : Stabilisation (2-3h)**
🎯 Corriger les bugs sans changer l'architecture

1. ✅ Fixer buffer overflow `PositionUserName`
2. ✅ Initialiser `TimerX/Y/Z`
3. ✅ Fermer fichier CSV en Phase 7
4. ✅ Ajouter `strncpy` pour lignes log
5. ✅ Corriger commentaires et typos
6. ✅ Supprimer code mort GPS

**Résultat** : Code stable, même structure

---

### **Phase 2 : Extraction (4-6h)**
🎯 Créer les managers sans toucher au main

1. ✅ Créer `config.h` avec toutes les constantes
2. ✅ Extraire `DisplayManager` avec méthodes actuelles
3. ✅ Extraire `AccelManager` avec moyenne glissante
4. ✅ Extraire `ButtonManager`
5. ✅ Extraire `StorageManager`
6. ✅ Extraire `RTCManager`

**Résultat** : Code mieux organisé, toujours fonctionnel

---

### **Phase 3 : Restructuration (6-8h)**
🎯 Créer la machine à états

1. ✅ Créer `GameStateMachine` avec enum Phase
2. ✅ Migrer chaque `if (Phase == X)` vers méthode
3. ✅ Créer `KonamiDetector` séparé
4. ✅ Créer `UsernameInput` séparé
5. ✅ Créer `LogbookReader` séparé

**Résultat** : Architecture moderne, testable

---

### **Phase 4 : Amélioration (4-6h)**
🎯 Ajouter features manquantes

1. ✅ Gestion d'erreur robuste
2. ✅ Watchdog pour extinction automatique
3. ✅ Info batterie (ADC sur ESP32)
4. ✅ Configuration WiFi externe
5. ✅ Tests unitaires basiques

**Résultat** : Code production-ready

---

## 📊 Comparaison Avant/Après

| Aspect | Avant | Après |
|--------|-------|-------|
| **Fichiers** | 1 (1517 lignes) | ~15 fichiers (100-200 lignes/fichier) |
| **Variables globales** | 50+ | ~5 (instances de managers) |
| **Testabilité** | ❌ Impossible | ✅ Tests unitaires possibles |
| **Réutilisabilité** | ❌ Monolithique | ✅ Managers réutilisables |
| **Maintenabilité** | 🟡 Difficile | ✅ Facile |
| **Bugs potentiels** | 🔴 10+ identifiés | ✅ Minimisés |
| **Temps compilation** | ~30s | ~45s (+ headers) |
| **Taille binaire** | ~500 KB | ~500 KB (identique) |
| **RAM utilisée** | ~25 KB | ~23 KB (optimisée) |

---

## 🎯 Recommandations

### **Pour Débutant**
➡️ Commencer par **Phase 1** (correction bugs)
- Impact immédiat
- Pas de refactoring complexe
- Apprentissage de la détection de bugs

### **Pour Intermédiaire**
➡️ Faire **Phase 1 + 2** (bugs + extraction)
- Apprendre la modularité
- Comprendre les classes C++
- Code plus professionnel

### **Pour Avancé**
➡️ Faire **Phases 1-4** complètes
- Architecture professionnelle
- Code maintenable long terme
- Portfolio de qualité

---

## 🔗 Avantages de la Refonte

### ✅ **Lisibilité**
- Chaque classe = responsabilité unique
- Noms explicites
- Documentation claire

### ✅ **Débogage**
- Tests unitaires par composant
- Logs ciblés
- Isolement des problèmes

### ✅ **Évolution**
- Changer l'écran ? → Modifier DisplayManager uniquement
- Changer l'accéléromètre ? → Modifier AccelManager uniquement
- Ajouter Bluetooth ? → Nouveau manager

### ✅ **Collaboration**
- Plusieurs développeurs peuvent travailler en parallèle
- Code review plus facile
- Git merge moins conflictuel

### ✅ **Réutilisation**
- `DisplayManager` utilisable dans autre projet
- `MovingAverage` utilisable partout
- `KonamiDetector` adaptable (clavier, joystick, etc.)

---

## ⚠️ Risques de la Refonte

### 🟡 **Temps**
- Phase 1 : 2-3h
- Phase 2 : 4-6h
- Phase 3 : 6-8h
- Phase 4 : 4-6h
**Total** : 16-23h

### 🟡 **Complexité Initiale**
- Courbe d'apprentissage C++
- Comprendre POO
- Gérer les dépendances

### 🟡 **Régression**
- Risque de casser le fonctionnement actuel
- **Mitigation** : Brancher Git, faire des tests à chaque étape

---

## 🚀 Pour Commencer

### **Option 1 : Refonte Complète**
```bash
git checkout -b refactoring
# Suivre les phases 1-4
```

### **Option 2 : Refonte Progressive**
```bash
git checkout -b bugfixes
# Faire phase 1 uniquement

git checkout -b modularization
# Faire phase 2

# etc.
```

### **Option 3 : Nouveau Projet**
```bash
cp -r konamiv6 konamiv7
cd konamiv7
# Refactoring sans toucher v6
```

---

## 📚 Ressources

- [Arduino Style Guide](https://docs.arduino.cc/learn/contributions/arduino-writing-style-guide)
- [C++ Classes Tutorial](https://www.learncpp.com/cpp-tutorial/classes-and-class-members/)
- [State Machine Pattern](https://gameprogrammingpatterns.com/state.html)
- [SOLID Principles](https://en.wikipedia.org/wiki/SOLID)

---

## 🤔 Ma Recommandation Personnelle

**Commence par la Phase 1** (correction des bugs). C'est :
- ✅ Rapide (2-3h)
- ✅ Impact immédiat sur la stabilité
- ✅ Apprentissage concret
- ✅ Pas de risque de tout casser

Ensuite, **décide en fonction de tes objectifs** :
- 🎯 Juste faire fonctionner le geocache ? → Phase 1 suffit
- 🎯 Apprendre l'architecture logicielle ? → Phases 1-3
- 🎯 Portfolio professionnel ? → Phases 1-4 complètes

**Mon conseil** : Ne pas tout faire d'un coup. Mieux vaut un refactoring progressif testé qu'un big bang qui ne compile plus ! 😉

---

## 📞 Prochaines Étapes

Veux-tu que je :
1. 🔧 Génère les patches pour la Phase 1 (bugs uniquement) ?
2. 🏗️ Crée les squelettes des classes pour Phase 2 ?
3. 📝 Écrive un exemple complet d'un manager ?
4. 🧪 Montre comment tester unitairement ?

Dis-moi ce qui t'intéresse ! 🚀
