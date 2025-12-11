/**
 * @file KonamiDetector.h
 * @brief Détecteur de la séquence Konami Code
 */

#ifndef KONAMI_DETECTOR_H
#define KONAMI_DETECTOR_H

#include "config.h"
#include "AccelManager.h"
#include "ButtonManager.h"

class KonamiDetector {
public:
    KonamiDetector();
    
    // Initialisation
    void begin(AccelManager* accel, ButtonManager* buttons);
    
    // Mise à jour (à appeler dans loop)
    void update();
    
    // État
    int getCurrentStep() const { return currentStep; }
    int getDevStep() const { return devStep; }
    bool isComplete() const { return currentStep >= KONAMI_LENGTH; }
    void reset();
    
    // Aide (pour affichage)
    int getHelpLevel(unsigned long startTime) const;
    
private:
    AccelManager* accel;
    ButtonManager* buttons;
    
    int currentStep;
    int devStep;  // Pour le code développeur
    
    // Séquence Konami attendue
    static const KonamiMove sequence[KONAMI_LENGTH];
    
    // Séquence développeur : A A B B B B A B A B A B A
    static const int devSequence[DEV_CODE_LENGTH];
    
    // Helpers
    bool checkMovement();
    bool checkDevCode();
};

#endif // KONAMI_DETECTOR_H
