/**
 * @file konamiv6.ino
 * @brief Konami Geocache - Geocache électronique basé sur le Konami Code
 * @version 7.0 (Refactored)
 * @date 2025-12-11
 * @author Sylvain LED
 * @repository https://github.com/sylvled/GeoCache_Konami
 * 
 * @description
 * Ce geocache demande au joueur de reproduire la séquence du célèbre Konami Code
 * en bougeant physiquement le boîtier :
 * HAUT HAUT BAS BAS GAUCHE DROITE GAUCHE DROITE B A
 * 
 * Une fois le code validé, le joueur peut saisir son pseudo et signer le logbook
 * électronique. Le logbook est consultable en inclinant le geocache.
 * 
 * @hardware
 * - ESP32 (Node32S / WROOM)
 * - Écran OLED SSD1306 128x32 (I2C)
 * - Accéléromètre MPU9250 (I2C)
 * - RTC DS3231 (I2C)
 * - 2 boutons tactiles (GPIO 4 et 15)
 * - Stockage: SPIFFS (Flash interne ESP32)
 * 
 * @pinout
 * - I2C SDA: GPIO 21
 * - I2C SCL: GPIO 22
 * - Bouton A: GPIO 4
 * - Bouton B: GPIO 15
 * 
 * @features
 * - Détection du Konami Code par mouvements 3D
 * - Interface gyroscopique pour la saisie
 * - Logbook électronique persistant (CSV)
 * - Système d'aide progressif
 * - Mode développeur (WiFi OTA + FTP)
 * 
 * @license MIT
 */

#include "config.h"
#include "GameStateMachine.h"

// ============================================================================
// INSTANCE GLOBALE
// ============================================================================

GameStateMachine game;

// ============================================================================
// SETUP
// ============================================================================

void setup() {
    // Initialiser le jeu
    if (!game.begin()) {
        // Erreur critique d'initialisation
        Serial.println("CRITICAL ERROR: Failed to initialize game!");
        
        // Boucle infinie en cas d'échec critique
        while (true) {
            delay(1000);
        }
    }
    
    Serial.println("=== Konami Geocache Ready ===");
}

// ============================================================================
// LOOP
// ============================================================================

void loop() {
    // Mise à jour de la machine à états
    game.update();
}

// ============================================================================
// FIN DU PROGRAMME
// ============================================================================

/**
 * NOTES DE DÉVELOPPEMENT
 * 
 * Ce code a été entièrement refactorisé depuis la version 6 monolithique.
 * 
 * Architecture:
 * - 15 fichiers modulaires au lieu d'un seul
 * - Machine à états claire (GameStateMachine)
 * - Managers séparés pour chaque composant hardware
 * - Composants logiques réutilisables
 * 
 * Améliorations:
 * - Correction de 10 bugs (buffer overflows, variables non initialisées, etc.)
 * - Protection des buffers avec strncpy/snprintf
 * - Gestion d'erreurs robuste
 * - Code testable unitairement
 * - Documentation complète
 * 
 * Pour compiler:
 * - Board: ESP32 Dev Module
 * - Upload Speed: 115200
 * - Flash Size: 4MB (avec SPIFFS)
 * - Partition Scheme: Default 4MB with spiffs
 * 
 * Bibliothèques requises:
 * - Adafruit GFX Library
 * - Adafruit SSD1306
 * - MPU9250_WE
 * - RTClib
 * - SimpleFTPServer (ESP32)
 * 
 * Pour activer le mode développeur:
 * Séquence: A A B B B B A B A B A B A
 * 
 * Une fois en mode dev:
 * - OTA: Utilisez l'IDE Arduino > Outils > Port > [IP du geocache]
 * - FTP: Connectez-vous à l'IP affichée (user/password dans credentials.h)
 * 
 * @see README.md pour la documentation complète
 */
