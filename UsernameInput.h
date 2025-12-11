/**
 * @file UsernameInput.h
 * @brief Gestionnaire de la saisie du pseudo utilisateur
 */

#ifndef USERNAME_INPUT_H
#define USERNAME_INPUT_H

#include "config.h"
#include "AccelManager.h"
#include "ButtonManager.h"

class UsernameInput {
public:
    UsernameInput();
    
    // Initialisation
    void begin(AccelManager* accel, ButtonManager* buttons);
    void reset();
    
    // Mise à jour (à appeler dans loop)
    void update();
    
    // État
    bool isFinished() const { return finished; }
    const char* getUsername() const { return username; }
    
    // Pour l'affichage
    void getDisplayString(char* buffer, size_t bufferSize) const;
    
private:
    AccelManager* accel;
    ButtonManager* buttons;
    
    char username[MAX_USERNAME_LEN + 1];
    char displayString[SCREEN_LENGTH + 1];
    
    float startingChar;
    int position;
    bool finished;
    
    // Helpers
    void updateScroll();
    void updateButtons();
    void buildDisplayString();
};

#endif // USERNAME_INPUT_H
