/**
 * @file LogbookReader.cpp
 * @brief Implémentation du lecteur de logbook
 */

#include "LogbookReader.h"
#include <string.h>

LogbookReader::LogbookReader() 
    : accel(nullptr),
      storage(nullptr),
      calculatedLogLine(1.0),
      currentLogLine(0),
      reading(false) {
    
    ligne1[0] = '\0';
    ligne2[0] = '\0';
    ligne3[0] = '\0';
    ligne4[0] = '\0';
}

void LogbookReader::begin(AccelManager* accelPtr, StorageManager* storagePtr) {
    accel = accelPtr;
    storage = storagePtr;
}

bool LogbookReader::startReading() {
    if (!storage || !accel) {
        return false;
    }
    
    if (!storage->openForReading()) {
        return false;
    }
    
    // Calibrer l'accéléromètre pour le Roll
    accel->autoOffsets();
    
    calculatedLogLine = 1.0;
    currentLogLine = 0;
    reading = true;
    
    // Effacer les buffers
    ligne1[0] = '\0';
    ligne2[0] = '\0';
    ligne3[0] = '\0';
    ligne4[0] = '\0';
    
    return true;
}

void LogbookReader::stopReading() {
    if (storage) {
        storage->closeReading();
    }
    reading = false;
}

void LogbookReader::update() {
    if (!reading || !accel || !storage) {
        return;
    }
    
    updateScroll();
    
    // Vérifier si on doit lire de nouvelles lignes
    int targetLine = (int)calculatedLogLine;
    
    if (currentLogLine > targetLine) {
        // Retour en arrière : on doit revenir au début et relire
        storage->seekToStart();
        currentLogLine = 0;
        ligne1[0] = '\0';
        ligne2[0] = '\0';
    }
    
    if (currentLogLine < targetLine) {
        readToLine(targetLine);
    }
}

void LogbookReader::updateScroll() {
    float roll = accel->getRoll();
    
    // Zone morte
    if (abs(roll) > FREEZONE) {
        // Accélération quadratique
        if (roll > 0) {
            calculatedLogLine += (roll * roll / ACCELERATOR);
        } else {
            calculatedLogLine -= (roll * roll / ACCELERATOR);
        }
        
        // Limite basse
        if (calculatedLogLine < 0) {
            calculatedLogLine = 0;
        }
    }
}

void LogbookReader::readToLine(int targetLine) {
    for (int i = currentLogLine; i < targetLine; i++) {
        StorageManager::LogEntry entry;
        
        if (storage->readNextLog(entry)) {
            // Décaler les lignes
            if (i != 0) {
                strncpy(ligne1, ligne3, LOG_PSEUDO_LEN - 1);
                ligne1[LOG_PSEUDO_LEN - 1] = '\0';
                strncpy(ligne2, ligne4, LOG_PSEUDO_LEN - 1);
                ligne2[LOG_PSEUDO_LEN - 1] = '\0';
            } else {
                // Premier log : effacer ligne1 et ligne2
                ligne1[0] = '\0';
                ligne2[0] = '\0';
            }
            
            // Nouvelle ligne dans ligne3/ligne4
            strncpy(ligne3, entry.date, LOG_PSEUDO_LEN - 1);
            ligne3[LOG_PSEUDO_LEN - 1] = '\0';
            strncpy(ligne4, entry.pseudo, LOG_PSEUDO_LEN - 1);
            ligne4[LOG_PSEUDO_LEN - 1] = '\0';
            
            currentLogLine = i + 1;
        } else {
            // Fin du fichier atteinte
            calculatedLogLine = currentLogLine;
            break;
        }
    }
}

void LogbookReader::getCurrentEntries(char* line1, char* line2, 
                                      char* line3, char* line4,
                                      int& currentLogNumber) const {
    if (line1) strcpy(line1, ligne1);
    if (line2) strcpy(line2, ligne2);
    if (line3) strcpy(line3, ligne3);
    if (line4) strcpy(line4, ligne4);
    currentLogNumber = currentLogLine;
}
