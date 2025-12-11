/**
 * @file config.h
 * @brief Configuration centrale pour le Konami Geocache
 * @version 7.0
 * @date 2025-12-11
 */

#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// CONFIGURATION MATÉRIEL
// ============================================================================

// Écran OLED SSD1306
#define SCREEN_WIDTH        128
#define SCREEN_HEIGHT       32
#define SCREEN_ADDRESS      0x3C
#define OLED_RESET          -1

// Accéléromètre MPU9250
#define MPU9250_ADDR        0x69  // 0x68 ou 0x69 selon AD0
#define ACC_RANGE           MPU9250_ACC_RANGE_2G
#define ACC_DLPF            MPU9250_DLPF_6
#define SAMPLE_RATE_DIV     5

// Boutons tactiles
#define TOUCH_PIN_A         4
#define TOUCH_PIN_B         15

// ============================================================================
// CONFIGURATION DÉTECTION MOUVEMENTS
// ============================================================================

// Moyenne glissante
#define TABLEAU             80      // Taille du buffer de moyenne

// Seuils de détection
#define TRIGGER             4500    // Seuil de déclenchement (unités brutes)
#define FREEZONE            4       // Zone morte en degrés pour Pitch/Roll

// Anti-rebond (en millisecondes)
#define DURATION_X          450
#define DURATION_Y          0       // Y ne doit jamais bouger
#define DURATION_Z          450

// ============================================================================
// CONFIGURATION INTERFACE UTILISATEUR
// ============================================================================

// Saisie du pseudo
#define SCREEN_LENGTH       20      // Longueur visible de l'alphabet
#define MAX_USERNAME_LEN    20      // Longueur max du pseudo (+ 1 pour \0)
#define ACCELERATOR         1500    // Vitesse de défilement (plus grand = plus lent)
#define STARTING_CHAR       15      // Position initiale (lettre P)

// Alphabet complet pour la saisie
#define ALPHABET "         ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789_!&()+-/*<=:>?@# FIN           "

// Positions spéciales dans l'alphabet
#define ALPHABET_FIN_POS    53      // Position du marqueur FIN

// ============================================================================
// CONFIGURATION SYSTÈME D'AIDE
// ============================================================================

#define HELP_INTERVAL       300000  // 5 minutes entre chaque niveau d'aide (ms)
#define HELP_LEVEL_MAX      4       // Nombre de niveaux d'aide

// ============================================================================
// CONFIGURATION STOCKAGE
// ============================================================================

#define LOG_FILE            "/data.csv"
#define LOG_DATE_LEN        11      // "DD/MM/YYYY\0"
#define LOG_PSEUDO_LEN      21      // 20 car + \0
#define LOG_TIME_LEN        9       // "HH:MM:SS\0"

// ============================================================================
// CONFIGURATION KONAMI CODE
// ============================================================================

#define KONAMI_LENGTH       10      // Longueur de la séquence

// Séquence Konami : UP UP DOWN DOWN LEFT RIGHT LEFT RIGHT B A
enum KonamiMove {
    MOVE_UP = 0,        // Z+
    MOVE_DOWN,          // Z-
    MOVE_LEFT,          // X-
    MOVE_RIGHT,         // X+
    MOVE_BUTTON_B,
    MOVE_BUTTON_A
};

// ============================================================================
// CONFIGURATION MODE DÉVELOPPEUR
// ============================================================================

#define DEV_CODE_LENGTH     13      // Longueur du code développeur
#define FTP_USER            "user"
#define FTP_PASSWORD        "password"
#define DEV_ACCEL_INTERVAL  10000   // Affichage accéléromètre toutes les 10s

// ============================================================================
// PHASES DU JEU
// ============================================================================

enum GamePhase {
    PHASE_WELCOME = 1,
    PHASE_KONAMI_CODE = 2,
    PHASE_CONGRATULATIONS = 3,
    PHASE_USERNAME_INPUT = 4,
    PHASE_DATE_SELECTION = 5,
    PHASE_SAVE_LOG = 6,
    PHASE_READ_LOGBOOK = 7,
    PHASE_DEV_MODE = 99
};

// ============================================================================
// CONFIGURATION AFFICHAGE
// ============================================================================

#define TEXT_SIZE_NORMAL    1
#define TEXT_SIZE_LARGE     2
#define TEXT_SIZE_XLARGE    3

// ============================================================================
// DEBUG
// ============================================================================

// #define DEBUG_SERIAL        // Décommenter pour activer le debug série
// #define DEBUG_ACCELEROMETER // Décommenter pour debug accéléromètre
// #define DEBUG_KONAMI        // Décommenter pour debug Konami

#ifdef DEBUG_SERIAL
    #define DEBUG_PRINT(x)   Serial.print(x)
    #define DEBUG_PRINTLN(x) Serial.println(x)
#else
    #define DEBUG_PRINT(x)
    #define DEBUG_PRINTLN(x)
#endif

#endif // CONFIG_H
