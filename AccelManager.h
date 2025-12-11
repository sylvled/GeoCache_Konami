/**
 * @file AccelManager.h
 * @brief Gestionnaire de l'accéléromètre MPU9250 avec moyenne glissante
 */

#ifndef ACCEL_MANAGER_H
#define ACCEL_MANAGER_H

#include <MPU9250_WE.h>
#include <Wire.h>
#include "config.h"

class AccelManager {
public:
    // Structure pour les données d'un axe
    struct AxisData {
        float raw;          // Valeur brute actuelle
        float mean;         // Moyenne glissante
        int status;         // -1 (négatif), 0 (neutre), +1 (positif)
        bool activated;     // Détection activée ou en période de blocage
        unsigned long timer; // Timer pour anti-rebond
    };
    
    AccelManager();
    
    // Initialisation
    bool begin();
    bool begin(uint8_t i2cAddress);
    
    // Mise à jour (à appeler dans loop)
    void update();
    
    // Récupération des données
    AxisData getAxisX() const { return axisX; }
    AxisData getAxisY() const { return axisY; }
    AxisData getAxisZ() const { return axisZ; }
    
    // Angles
    float getPitch() const;
    float getRoll() const;
    
    // Température
    float getTemperature() const;
    
    // Reset des offsets pour calibration
    void autoOffsets();
    
    // Debug
    void printRawValues() const;
    
private:
    MPU9250_WE mpu;
    
    // Buffers pour moyenne glissante
    float bufferX[TABLEAU];
    float bufferY[TABLEAU];
    float bufferZ[TABLEAU];
    int bufferIndex;
    
    // Sommes pour moyenne rapide
    float sumX;
    float sumY;
    float sumZ;
    
    // Données des axes
    AxisData axisX;
    AxisData axisY;
    AxisData axisZ;
    
    // Helpers privés
    void initializeBuffers();
    void updateAxis(AxisData& axis, float rawValue, float& sum, 
                    float* buffer, unsigned int duration);
};

#endif // ACCEL_MANAGER_H
