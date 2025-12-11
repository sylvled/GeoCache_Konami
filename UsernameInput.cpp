/**
 * @file UsernameInput.cpp
 * @brief Implémentation de la saisie du pseudo
 */

#include "UsernameInput.h"
#include <string.h>

UsernameInput::UsernameInput() 
    : accel(nullptr),
      buttons(nullptr),
      startingChar(STARTING_CHAR),
      position(0),
      finished(false) {
    strcpy(username, "PSEUDO");
}

void UsernameInput::begin(AccelManager* accelPtr, ButtonManager* buttonsPtr) {
    accel = accelPtr;
    buttons = buttonsPtr;
    reset();
}

void UsernameInput::reset() {
    strcpy(username, "PSEUDO");
    startingChar = STARTING_CHAR;
    position = 0;
    finished = false;
}

void UsernameInput::update() {
    if (!accel || !buttons || finished) {
        return;
    }
    
    updateScroll();
    updateButtons();
    buildDisplayString();
}

void UsernameInput::updateScroll() {
    float pitch = accel->getPitch();
    
    int alphabetLen = strlen(ALPHABET);
    
    // Zone morte
    if (abs(pitch) > FREEZONE) {
        // Accélération quadratique pour un meilleur contrôle
        if (pitch > 0) {
            startingChar += (pitch * pitch / ACCELERATOR);
        } else {
            startingChar -= (pitch * pitch / ACCELERATOR);
        }
        
        // Limites
        if (startingChar < 0) {
            startingChar = 0;
        }
        if (startingChar > (alphabetLen - SCREEN_LENGTH)) {
            startingChar = alphabetLen - SCREEN_LENGTH;
        }
    }
    
    // Mettre à jour le caractère actuel dans le username
    if (startingChar >= ALPHABET_FIN_POS) {
        username[position] = '\0';  // Marquer la fin
    } else {
        int charIndex = (int)startingChar + 9;  // Position centrale
        if (charIndex >= 0 && charIndex < alphabetLen) {
            username[position] = ALPHABET[charIndex];
        }
    }
}

void UsernameInput::updateButtons() {
    // Bouton A : reculer d'une position
    if (buttons->isAPressedEdge()) {
        if (position > 0) {
            position--;
        }
    }
    
    // Bouton B : avancer d'une position
    if (buttons->isBPressedEdge()) {
        // Si on est sur FIN, terminer
        if (startingChar >= ALPHABET_FIN_POS) {
            finished = true;
            buttons->waitForBRelease();
            return;
        }
        
        // Sinon, avancer d'une position
        if (position < MAX_USERNAME_LEN - 1) {
            position++;
        }
    }
}

void UsernameInput::buildDisplayString() {
    int alphabetLen = strlen(ALPHABET);
    int startIdx = (int)startingChar;
    
    // Partie gauche (9 caractères)
    for (int j = 0; j < 9; j++) {
        int idx = j + startIdx;
        if (idx >= 0 && idx < alphabetLen) {
            displayString[j] = ALPHABET[idx];
        } else {
            displayString[j] = ' ';
        }
    }
    
    // Partie centrale (parenthèses + caractère sélectionné)
    displayString[9] = '(';
    displayString[13] = ')';
    
    if (startingChar >= ALPHABET_FIN_POS) {
        displayString[10] = 'F';
        displayString[11] = 'I';
        displayString[12] = 'N';
    } else {
        displayString[10] = ' ';
        int centerIdx = startIdx + 9;
        if (centerIdx >= 0 && centerIdx < alphabetLen) {
            displayString[11] = ALPHABET[centerIdx];
        } else {
            displayString[11] = ' ';
        }
        displayString[12] = ' ';
    }
    
    // Partie droite (7 caractères)
    for (int j = 14; j <= SCREEN_LENGTH; j++) {
        int idx = j - 4 + startIdx;
        if (idx >= 0 && idx < alphabetLen) {
            displayString[j] = ALPHABET[idx];
        } else {
            displayString[j] = ' ';
        }
    }
    
    displayString[SCREEN_LENGTH] = '\0';
}

void UsernameInput::getDisplayString(char* buffer, size_t bufferSize) const {
    strncpy(buffer, displayString, bufferSize - 1);
    buffer[bufferSize - 1] = '\0';
}
