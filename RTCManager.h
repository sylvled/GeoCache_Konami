/**
 * @file RTCManager.h
 * @brief Gestionnaire de l'horloge temps réel DS3231
 */

#ifndef RTC_MANAGER_H
#define RTC_MANAGER_H

#include "RTClib.h"
#include "config.h"

class RTCManager {
public:
    RTCManager();
    
    // Initialisation
    bool begin();
    
    // Vérifications
    bool isRunning() const;
    bool lostPower() const;
    
    // Lecture de l'heure
    DateTime now() const;
    
    // Formatage
    void formatDate(char* buffer, size_t bufferSize) const;
    void formatTime(char* buffer, size_t bufferSize) const;
    void formatDateTime(char* buffer, size_t bufferSize) const;
    
    // Température du RTC
    float getTemperature() const;
    
private:
    RTC_DS3231 rtc;
    bool initialized;
};

#endif // RTC_MANAGER_H
