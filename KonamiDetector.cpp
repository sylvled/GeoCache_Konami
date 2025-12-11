/**
 * @file KonamiDetector.cpp
 * @brief Implémentation du détecteur Konami Code
 */

#include "KonamiDetector.h"

// Séquence Konami : UP UP DOWN DOWN LEFT RIGHT LEFT RIGHT B A
const KonamiMove KonamiDetector::sequence[KONAMI_LENGTH] = {
    MOVE_UP,      // 0: Z+
    MOVE_UP,      // 1: Z+
    MOVE_DOWN,    // 2: Z-
    MOVE_DOWN,    // 3: Z-
    MOVE_LEFT,    // 4: X-
    MOVE_RIGHT,   // 5: X+
    MOVE_LEFT,    // 6: X-
    MOVE_RIGHT,   // 7: X+
    MOVE_BUTTON_B,// 8: B
    MOVE_BUTTON_A // 9: A
};

// Code développeur : A A B B B B A B A B A B A
// Représenté comme: 0=A, 1=B
const int KonamiDetector::devSequence[DEV_CODE_LENGTH] = {
    0, 0, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0
};

KonamiDetector::KonamiDetector() 
    : accel(nullptr),
      buttons(nullptr),
      currentStep(0),
      devStep(0) {
}

void KonamiDetector::begin(AccelManager* accelPtr, ButtonManager* buttonsPtr) {
    accel = accelPtr;
    buttons = buttonsPtr;
    currentStep = 0;
    devStep = 0;
}

void KonamiDetector::update() {
    if (!accel || !buttons) {
        return;
    }
    
    // Vérifier le mouvement Konami
    checkMovement();
    
    // Vérifier le code développeur en parallèle
    checkDevCode();
}

bool KonamiDetector::checkMovement() {
    // Si déjà complet, on ne continue pas
    if (isComplete()) {
        return true;
    }
    
    AccelManager::AxisData x = accel->getAxisX();
    AccelManager::AxisData y = accel->getAxisY();
    AccelManager::AxisData z = accel->getAxisZ();
    
    // Vérifier Y : tout mouvement sur Y annule le code
    if (abs(y.raw - y.mean) > TRIGGER) {
        DEBUG_PRINTLN("Y movement detected - resetting");
        currentStep = 0;
        return false;
    }
    
    // Vérifier le mouvement attendu
    KonamiMove expected = sequence[currentStep];
    bool moveDetected = false;
    
    switch (expected) {
        case MOVE_UP:
            if (!z.activated && z.status == 1) {
                moveDetected = true;
                DEBUG_PRINTLN("UP detected");
            }
            break;
            
        case MOVE_DOWN:
            if (!z.activated && z.status == -1) {
                moveDetected = true;
                DEBUG_PRINTLN("DOWN detected");
            }
            break;
            
        case MOVE_LEFT:
            if (!x.activated && x.status == -1) {
                moveDetected = true;
                DEBUG_PRINTLN("LEFT detected");
            }
            break;
            
        case MOVE_RIGHT:
            if (!x.activated && x.status == 1) {
                moveDetected = true;
                DEBUG_PRINTLN("RIGHT detected");
            }
            break;
            
        case MOVE_BUTTON_B:
            if (buttons->isBPressedEdge()) {
                moveDetected = true;
                DEBUG_PRINTLN("B detected");
            }
            break;
            
        case MOVE_BUTTON_A:
            if (buttons->isAPressedEdge()) {
                moveDetected = true;
                DEBUG_PRINTLN("A detected");
            }
            break;
    }
    
    if (moveDetected) {
        currentStep++;
        DEBUG_PRINT("Konami step: ");
        DEBUG_PRINTLN(currentStep);
        return true;
    }
    
    // Vérifier si un mauvais mouvement a été fait
    bool wrongMove = false;
    
    if (currentStep < 8) {  // Avant les boutons
        // Vérifier les mouvements Z incorrects
        if (!z.activated && z.status != 0) {
            if ((expected == MOVE_UP && z.status == -1) ||
                (expected == MOVE_DOWN && z.status == 1) ||
                (expected != MOVE_UP && expected != MOVE_DOWN && z.status != 0)) {
                wrongMove = true;
            }
        }
        
        // Vérifier les mouvements X incorrects
        if (!x.activated && x.status != 0) {
            if ((expected == MOVE_LEFT && x.status == 1) ||
                (expected == MOVE_RIGHT && x.status == -1) ||
                (expected != MOVE_LEFT && expected != MOVE_RIGHT && x.status != 0)) {
                wrongMove = true;
            }
        }
    }
    
    // Vérifier les mauvais boutons
    if (expected == MOVE_BUTTON_B && buttons->isAPressedEdge()) {
        wrongMove = true;
    }
    if (expected == MOVE_BUTTON_A && buttons->isBPressedEdge()) {
        wrongMove = true;
    }
    
    if (wrongMove) {
        DEBUG_PRINTLN("Wrong move - resetting");
        currentStep = 0;
    }
    
    return false;
}

bool KonamiDetector::checkDevCode() {
    // Vérifier la séquence du code développeur
    bool buttonPressed = false;
    int buttonValue = -1;
    
    if (buttons->isAPressedEdge()) {
        buttonPressed = true;
        buttonValue = 0;  // A
    } else if (buttons->isBPressedEdge()) {
        buttonPressed = true;
        buttonValue = 1;  // B
    }
    
    if (buttonPressed) {
        if (buttonValue == devSequence[devStep]) {
            devStep++;
            DEBUG_PRINT("Dev step: ");
            DEBUG_PRINTLN(devStep);
            
            if (devStep >= DEV_CODE_LENGTH) {
                DEBUG_PRINTLN("Dev code complete!");
                return true;
            }
        } else {
            devStep = 0;
            // Vérifier si c'est le début de la séquence
            if (buttonValue == devSequence[0]) {
                devStep = 1;
            }
        }
    }
    
    return false;
}

void KonamiDetector::reset() {
    currentStep = 0;
    devStep = 0;
}

int KonamiDetector::getHelpLevel(unsigned long startTime) const {
    unsigned long elapsed = millis() - startTime;
    int level = (int)(elapsed / HELP_INTERVAL);
    return min(level, HELP_LEVEL_MAX);
}
