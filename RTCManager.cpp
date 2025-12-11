/**
 * @file RTCManager.cpp
 * @brief Implémentation du gestionnaire RTC
 */

#include "RTCManager.h"
#include <stdio.h>

RTCManager::RTCManager() 
    : initialized(false) {
}

bool RTCManager::begin() {
    if (!rtc.begin()) {
        DEBUG_PRINTLN("Couldn't find RTC");
        initialized = false;
        return false;
    }
    
    DEBUG_PRINTLN("RTC initialized");
    
    if (rtc.lostPower()) {
        DEBUG_PRINTLN("RTC lost power, setting default time");
        // Définir une date par défaut si l'horloge a perdu l'alimentation
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    }
    
    initialized = true;
    return true;
}

bool RTCManager::isRunning() const {
    return initialized && !rtc.lostPower();
}

bool RTCManager::lostPower() const {
    return rtc.lostPower();
}

DateTime RTCManager::now() const {
    if (!initialized) {
        // Retourner un datetime par défaut si non initialisé
        return DateTime(2024, 1, 1, 0, 0, 0);
    }
    return rtc.now();
}

void RTCManager::formatDate(char* buffer, size_t bufferSize) const {
    DateTime dt = now();
    snprintf(buffer, bufferSize, "%d/%d/%d", 
             dt.day(), dt.month(), dt.year());
}

void RTCManager::formatTime(char* buffer, size_t bufferSize) const {
    DateTime dt = now();
    snprintf(buffer, bufferSize, "%02d:%02d:%02d", 
             dt.hour(), dt.minute(), dt.second());
}

void RTCManager::formatDateTime(char* buffer, size_t bufferSize) const {
    DateTime dt = now();
    snprintf(buffer, bufferSize, "%d/%d/%d %02d:%02d:%02d",
             dt.day(), dt.month(), dt.year(),
             dt.hour(), dt.minute(), dt.second());
}

float RTCManager::getTemperature() const {
    if (!initialized) {
        return 0.0;
    }
    return rtc.getTemperature();
}
