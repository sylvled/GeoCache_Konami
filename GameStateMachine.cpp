/**
 * @file GameStateMachine.cpp
 * @brief Implémentation de la machine à états principale
 */

#include "GameStateMachine.h"
#include "credentials.h"
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include <SimpleFTPServer.h>

GameStateMachine::GameStateMachine() 
    : currentPhase(PHASE_WELCOME),
      gameStartTime(0) {
}

bool GameStateMachine::begin() {
    DEBUG_PRINTLN("=== Konami Geocache Initializing ===");
    
    // Initialiser Serial
    Serial.begin(115200);
    delay(100);
    
    // Initialiser I2C
    Wire.begin();
    
    // Initialiser l'écran
    if (!display.begin()) {
        DEBUG_PRINTLN("Display initialization failed!");
        return false;
    }
    DEBUG_PRINTLN("Display OK");
    
    // Initialiser l'accéléromètre
    if (!accel.begin()) {
        DEBUG_PRINTLN("Accelerometer initialization failed!");
        display.showWaitMessage("MPU9250 Error!");
        delay(3000);
        // On continue quand même
    } else {
        DEBUG_PRINTLN("Accelerometer OK");
    }
    
    // Initialiser les boutons
    buttons.begin();
    DEBUG_PRINTLN("Buttons OK");
    
    // Initialiser le RTC
    if (!rtc.begin()) {
        DEBUG_PRINTLN("RTC initialization failed!");
        // On continue quand même
    } else {
        DEBUG_PRINTLN("RTC OK");
    }
    
    // Initialiser le stockage
    if (!storage.begin()) {
        DEBUG_PRINTLN("SPIFFS initialization failed!");
        display.showWaitMessage("SPIFFS Error!");
        delay(3000);
        // On continue quand même
    } else {
        DEBUG_PRINTLN("SPIFFS OK");
    }
    
    // Initialiser les composants logiques
    konami.begin(&accel, &buttons);
    usernameInput.begin(&accel, &buttons);
    logbookReader.begin(&accel, &storage);
    
    DEBUG_PRINTLN("=== Initialization Complete ===");
    
    // Démarrer en phase de bienvenue
    transitionTo(PHASE_WELCOME);
    
    return true;
}

void GameStateMachine::update() {
    // Mise à jour des entrées
    accel.update();
    buttons.update();
    
    // Machine à états
    switch (currentPhase) {
        case PHASE_WELCOME:
            phaseWelcome();
            break;
        case PHASE_KONAMI_CODE:
            phaseKonamiCode();
            break;
        case PHASE_CONGRATULATIONS:
            phaseCongratulations();
            break;
        case PHASE_USERNAME_INPUT:
            phaseUsernameInput();
            break;
        case PHASE_DATE_SELECTION:
            phaseDateSelection();
            break;
        case PHASE_SAVE_LOG:
            phaseSaveLog();
            break;
        case PHASE_READ_LOGBOOK:
            phaseReadLogbook();
            break;
        case PHASE_DEV_MODE:
            phaseDevMode();
            break;
    }
}

void GameStateMachine::transitionTo(GamePhase newPhase) {
    DEBUG_PRINT("Transition to phase: ");
    DEBUG_PRINTLN(newPhase);
    currentPhase = newPhase;
}

void GameStateMachine::phaseWelcome() {
    showWelcomeMessages();
    showCountdown();
    
    // Démarrer le jeu
    gameStartTime = millis();
    konami.reset();
    transitionTo(PHASE_KONAMI_CODE);
}

void GameStateMachine::phaseKonamiCode() {
    // Mettre à jour le détecteur Konami
    konami.update();
    
    // Vérifier le code développeur
    if (konami.getDevStep() >= DEV_CODE_LENGTH) {
        transitionTo(PHASE_DEV_MODE);
        return;
    }
    
    // Afficher la progression
    int helpLevel = konami.getHelpLevel(gameStartTime);
    display.showKonamiProgress(konami.getCurrentStep(), helpLevel);
    
    // Vérifier si le code est complet
    if (konami.isComplete()) {
        transitionTo(PHASE_CONGRATULATIONS);
    }
    
    delay(10);
}

void GameStateMachine::phaseCongratulations() {
    display.playSuccessAnimation();
    showCongratsMessages();
    showLogInstructions();
    
    usernameInput.reset();
    transitionTo(PHASE_USERNAME_INPUT);
}

void GameStateMachine::phaseUsernameInput() {
    usernameInput.update();
    
    // Obtenir la chaîne d'affichage
    char displayStr[SCREEN_LENGTH + 1];
    usernameInput.getDisplayString(displayStr, sizeof(displayStr));
    
    // Afficher
    display.showUsernameInput(displayStr, usernameInput.getUsername());
    
    // Vérifier si terminé
    if (usernameInput.isFinished()) {
        transitionTo(PHASE_DATE_SELECTION);
    }
}

void GameStateMachine::phaseDateSelection() {
    // La date est gérée automatiquement par le RTC
    // On passe directement à la sauvegarde
    transitionTo(PHASE_SAVE_LOG);
}

void GameStateMachine::phaseSaveLog() {
    // Créer l'entrée de log
    StorageManager::LogEntry entry;
    
    // Date
    rtc.formatDate(entry.date, sizeof(entry.date));
    
    // Pseudo
    strncpy(entry.pseudo, usernameInput.getUsername(), LOG_PSEUDO_LEN - 1);
    entry.pseudo[LOG_PSEUDO_LEN - 1] = '\0';
    
    // Durée (temps écoulé depuis le début)
    entry.duration = (millis() - gameStartTime) / 1000;
    
    // Température
    entry.temperature = accel.getTemperature();
    
    // Heure
    rtc.formatTime(entry.time, sizeof(entry.time));
    
    // Sauvegarder
    bool success = storage.appendLog(entry);
    
    // Afficher le résultat
    display.clear();
    display.setCursor(0, 0);
    if (success) {
        display.println();
        display.println("Log bien inscrit.");
        display.println("Si fini: remettre le");
        display.println("geocache en place.");
    } else {
        display.println();
        display.println("Erreur sauvegarde!");
        display.println("SPIFFS probleme.");
    }
    display.show();
    
    waitForButtonB("B : Lire le logbook");
    
    transitionTo(PHASE_READ_LOGBOOK);
}

void GameStateMachine::phaseReadLogbook() {
    static bool initialized = false;
    
    if (!initialized) {
        // Afficher les instructions
        display.clear();
        display.setCursor(0, 0);
        display.println();
        display.println("Inclinez le GC pour");
        display.println("defiler le LogBook.");
        display.show();
        waitForButtonB("B pour la suite");
        
        display.clear();
        display.setCursor(0, 0);
        display.println();
        display.println("Avant de partir :");
        display.println("Raccrocher le GC");
        display.println("a sa place.");
        display.show();
        waitForButtonB("B pour la suite");
        
        display.clear();
        display.setCursor(0, 0);
        display.println();
        display.println("S'il est bien");
        display.println("en place, l'ecran");
        display.println("s'eteindra.");
        display.show();
        waitForButtonB("B pour la suite");
        
        display.clearAndShow();
        
        if (!logbookReader.startReading()) {
            DEBUG_PRINTLN("Failed to open logbook");
            display.showWaitMessage("Erreur ouverture log");
            delay(3000);
            return;
        }
        
        initialized = true;
    }
    
    // Mise à jour du lecteur
    logbookReader.update();
    
    // Obtenir les données courantes
    char line1[LOG_PSEUDO_LEN];
    char line2[LOG_PSEUDO_LEN];
    char line3[LOG_PSEUDO_LEN];
    char line4[LOG_PSEUDO_LEN];
    int logNumber;
    
    logbookReader.getCurrentEntries(line1, line2, line3, line4, logNumber);
    
    // Afficher
    display.showLogEntry(line1, line2, line3, line4, logNumber);
    
    // Cette phase ne se termine jamais (sauf extinction)
}

void GameStateMachine::phaseDevMode() {
    display.clearAndShow();
    display.showWaitMessage("Mode developpeur");
    
    DEBUG_PRINTLN("Entering developer mode");
    
    // Connexion WiFi
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    int attempts = 0;
    while (WiFi.waitForConnectResult() != WL_CONNECTED && attempts < 20) {
        display.showWaitMessage("Connexion WiFi...");
        delay(500);
        attempts++;
    }
    
    if (WiFi.status() != WL_CONNECTED) {
        display.showWaitMessage("Pas de WiFi ici.");
        delay(5000);
        ESP.restart();
        return;
    }
    
    // Configuration OTA
    ArduinoOTA
        .onStart([]() {
            String type = (ArduinoOTA.getCommand() == U_FLASH) ? "sketch" : "filesystem";
            DEBUG_PRINTLN("Start updating " + type);
        })
        .onEnd([]() {
            DEBUG_PRINTLN("\nEnd");
        })
        .onProgress([](unsigned int progress, unsigned int total) {
            DEBUG_PRINT("Progress: ");
            DEBUG_PRINTLN(progress / (total / 100));
        })
        .onError([](ota_error_t error) {
            DEBUG_PRINT("Error[");
            DEBUG_PRINT(error);
            DEBUG_PRINTLN("]: ");
        });
    
    ArduinoOTA.begin();
    
    // Afficher l'IP
    char ip[16];
    sprintf(ip, "%d.%d.%d.%d", 
            WiFi.localIP()[0], WiFi.localIP()[1], 
            WiFi.localIP()[2], WiFi.localIP()[3]);
    display.showDeviceInfo(ip);
    
    DEBUG_PRINT("IP address: ");
    DEBUG_PRINTLN(ip);
    
    // Démarrer le serveur FTP
    FtpServer ftpSrv;
    ftpSrv.begin(FTP_USER, FTP_PASSWORD);
    DEBUG_PRINTLN("FTP server started");
    
    // Boucle infinie du mode développeur
    unsigned long lastAccelPrint = 0;
    while (true) {
        ArduinoOTA.handle();
        ftpSrv.handleFTP();
        
        // Afficher les valeurs de l'accéléromètre toutes les 10s
        if (millis() - lastAccelPrint > DEV_ACCEL_INTERVAL) {
            accel.update();
            AccelManager::AxisData x = accel.getAxisX();
            AccelManager::AxisData y = accel.getAxisY();
            AccelManager::AxisData z = accel.getAxisZ();
            
            display.clear();
            display.setCursor(0, 0);
            display.print("AccX: ");
            display.println((int)x.raw);
            display.print("AccY: ");
            display.println((int)y.raw);
            display.print("AccZ: ");
            display.println((int)z.raw);
            display.show();
            
            lastAccelPrint = millis();
        }
        
        delay(100);
    }
}

// ============================================================================
// HELPERS
// ============================================================================

void GameStateMachine::waitForButtonB(const char* message) {
    if (message) {
        display.setCursor(0, 0);
        display.println(message);
        display.show();
    }
    
    while (true) {
        buttons.update();
        
        // Attendre le front descendant (relâchement)
        if (buttons.isBPressedEdge()) {
            // Bouton appuyé, attendre le relâchement
            while (buttons.isPressed()) {
                delay(10);
                buttons.update();
            }
            break;
        }
        delay(10);
    }
}

void GameStateMachine::showCountdown() {
    for (int i = 5; i > 0; i--) {
        display.showCountdown(i);
        delay(1000);
    }
}

void GameStateMachine::showWelcomeMessages() {
    for (int page = 0; page < 7; page++) {
        display.showWelcomePage(page);
        waitForButtonB("B pour continuer.");
    }
}

void GameStateMachine::showCongratsMessages() {
    display.showCongratulations();
    waitForButtonB("B pour la suite");
    
    display.clear();
    display.setCursor(0, 0);
    display.println();
    display.print("Voici venu le moment de loguer.");
    display.show();
    waitForButtonB("B pour la suite");
    
    display.clear();
    display.setCursor(0, 0);
    display.println();
    display.print("Ici, pas de papier,  pas de stylo. Mais unlogbook electronique.");
    display.show();
    waitForButtonB("B pour la suite");
}

void GameStateMachine::showLogInstructions() {
    display.clear();
    display.setCursor(0, 0);
    display.println();
    display.print("Incliner le GC pour  defiler les lettres. A recule. B avance.");
    display.show();
    waitForButtonB("B pour la suite");
}
