/**
 * @file ButtonManager.h
 * @brief Gestionnaire des boutons tactiles A et B
 */

#ifndef BUTTON_MANAGER_H
#define BUTTON_MANAGER_H

#include <Arduino.h>
#include "config.h"

class ButtonManager {
public:
    ButtonManager();
    
    // Initialisation
    void begin();
    
    // Mise à jour (à appeler dans loop)
    void update();
    
    // Détection de front montant (appui)
    bool isAPressedEdge();
    bool isBPressedEdge();
    
    // État actuel
    bool isAPressed() const;
    bool isBPressed() const;
    bool isPressed() const { return isBPressed(); }  // Pour compatibilité
    
    // Attendre un bouton (bloquant)
    void waitForBRelease();
    
private:
    int touchAStatus;
    int lastTouchAStatus;
    int touchBStatus;
    int lastTouchBStatus;
    
    bool aEdgeDetected;
    bool bEdgeDetected;
};

#endif // BUTTON_MANAGER_H
