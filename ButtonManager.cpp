/**
 * @file ButtonManager.cpp
 * @brief Implémentation du gestionnaire de boutons
 */

#include "ButtonManager.h"

ButtonManager::ButtonManager() 
    : touchAStatus(LOW),
      lastTouchAStatus(LOW),
      touchBStatus(LOW),
      lastTouchBStatus(LOW),
      aEdgeDetected(false),
      bEdgeDetected(false) {
}

void ButtonManager::begin() {
    pinMode(TOUCH_PIN_A, INPUT);
    pinMode(TOUCH_PIN_B, INPUT);
    
    // Lecture initiale
    touchAStatus = digitalRead(TOUCH_PIN_A);
    touchBStatus = digitalRead(TOUCH_PIN_B);
    lastTouchAStatus = touchAStatus;
    lastTouchBStatus = touchBStatus;
}

void ButtonManager::update() {
    // Reset des flags de détection
    aEdgeDetected = false;
    bEdgeDetected = false;
    
    // Lecture bouton A
    touchAStatus = digitalRead(TOUCH_PIN_A);
    if (touchAStatus != lastTouchAStatus) {
        if (touchAStatus == HIGH) {
            aEdgeDetected = true;
        }
        lastTouchAStatus = touchAStatus;
    }
    
    // Lecture bouton B
    touchBStatus = digitalRead(TOUCH_PIN_B);
    if (touchBStatus != lastTouchBStatus) {
        if (touchBStatus == HIGH) {
            bEdgeDetected = true;
        }
        lastTouchBStatus = touchBStatus;
    }
}

bool ButtonManager::isAPressedEdge() {
    return aEdgeDetected;
}

bool ButtonManager::isBPressedEdge() {
    return bEdgeDetected;
}

bool ButtonManager::isAPressed() const {
    return touchAStatus == HIGH;
}

bool ButtonManager::isBPressed() const {
    return touchBStatus == HIGH;
}

void ButtonManager::waitForBRelease() {
    while (digitalRead(TOUCH_PIN_B) == HIGH) {
        delay(10);
    }
    // Reset du statut après attente
    touchBStatus = LOW;
    lastTouchBStatus = LOW;
}
