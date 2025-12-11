/**
 * @file AccelManager.cpp
 * @brief Implémentation du gestionnaire d'accéléromètre
 */

#include "AccelManager.h"

AccelManager::AccelManager() 
    : mpu(MPU9250_ADDR),
      bufferIndex(0),
      sumX(0), sumY(0), sumZ(0) {
    
    // Initialisation des structures
    axisX = {0, 0, 0, true, 0};
    axisY = {0, 0, 0, true, 0};
    axisZ = {0, 0, 0, true, 0};
}

bool AccelManager::begin() {
    return begin(MPU9250_ADDR);
}

bool AccelManager::begin(uint8_t i2cAddress) {
    mpu = MPU9250_WE(i2cAddress);
    
    if (!mpu.init()) {
        DEBUG_PRINTLN("MPU9250 does not respond");
        return false;
    }
    
    DEBUG_PRINTLN("MPU9250 is connected");
    
    // Configuration
    mpu.setSampleRateDivider(SAMPLE_RATE_DIV);
    mpu.setAccRange(ACC_RANGE);
    mpu.enableAccDLPF(true);
    mpu.setAccDLPF(ACC_DLPF);
    
    // Initialisation des buffers
    initializeBuffers();
    
    return true;
}

void AccelManager::initializeBuffers() {
    // Lecture initiale
    xyzFloat accRaw = mpu.getAccRawValues();
    
    // Remplir tous les buffers avec la première valeur
    for (int i = 0; i < TABLEAU; i++) {
        bufferX[i] = accRaw.x;
        bufferY[i] = accRaw.y;
        bufferZ[i] = accRaw.z;
    }
    
    // Initialiser les sommes
    sumX = accRaw.x * TABLEAU;
    sumY = accRaw.y * TABLEAU;
    sumZ = accRaw.z * TABLEAU;
    
    // Initialiser les moyennes
    axisX.mean = accRaw.x;
    axisY.mean = accRaw.y;
    axisZ.mean = accRaw.z;
    
    bufferIndex = 0;
}

void AccelManager::update() {
    // Lecture des valeurs brutes
    xyzFloat accRaw = mpu.getAccRawValues();
    
    // Mise à jour de chaque axe
    updateAxis(axisX, accRaw.x, sumX, bufferX, DURATION_X);
    updateAxis(axisY, accRaw.y, sumY, bufferY, DURATION_Y);
    updateAxis(axisZ, accRaw.z, sumZ, bufferZ, DURATION_Z);
    
    // Incrémenter l'index du buffer circulaire
    bufferIndex = (bufferIndex + 1) % TABLEAU;
}

void AccelManager::updateAxis(AxisData& axis, float rawValue, float& sum,
                               float* buffer, unsigned int duration) {
    // Mise à jour de la valeur brute
    axis.raw = rawValue;
    
    // Mise à jour de la moyenne glissante
    sum = sum - buffer[bufferIndex] + rawValue;
    axis.mean = sum / TABLEAU;
    buffer[bufferIndex] = rawValue;
    
    // Vérification de la zone neutre
    if (abs(rawValue - axis.mean) < TRIGGER) {
        axis.status = 0;
    }
    
    // Détection de mouvement (seulement si activé)
    if (axis.activated) {
        if (axis.status == 0) {  // On part de l'état neutre
            if (rawValue > (axis.mean + TRIGGER)) {
                axis.timer = millis();
                axis.status = 1;  // Mouvement positif
                axis.activated = false;
            } 
            else if (rawValue < (axis.mean - TRIGGER)) {
                axis.timer = millis();
                axis.status = -1;  // Mouvement négatif
                axis.activated = false;
            }
        }
    } else {
        // Vérifier si le délai anti-rebond est écoulé
        if ((millis() - axis.timer) > duration) {
            axis.activated = true;
        }
    }
}

float AccelManager::getPitch() const {
    return mpu.getPitch();
}

float AccelManager::getRoll() const {
    return mpu.getRoll();
}

float AccelManager::getTemperature() const {
    return mpu.getTemperature();
}

void AccelManager::autoOffsets() {
    mpu.autoOffsets();
}

void AccelManager::printRawValues() const {
    Serial.print("X: ");
    Serial.print(axisX.raw);
    Serial.print(" (");
    Serial.print(axisX.mean);
    Serial.print(")  Y: ");
    Serial.print(axisY.raw);
    Serial.print(" (");
    Serial.print(axisY.mean);
    Serial.print(")  Z: ");
    Serial.print(axisZ.raw);
    Serial.print(" (");
    Serial.print(axisZ.mean);
    Serial.println(")");
}
