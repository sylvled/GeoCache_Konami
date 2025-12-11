/**
 * @file LogbookReader.h
 * @brief Lecteur du logbook avec défilement gyroscopique
 */

#ifndef LOGBOOK_READER_H
#define LOGBOOK_READER_H

#include "config.h"
#include "AccelManager.h"
#include "StorageManager.h"

class LogbookReader {
public:
    LogbookReader();
    
    // Initialisation
    void begin(AccelManager* accel, StorageManager* storage);
    
    // Démarrage/arrêt
    bool startReading();
    void stopReading();
    
    // Mise à jour (à appeler dans loop)
    void update();
    
    // Données actuelles pour l'affichage
    void getCurrentEntries(char* line1, char* line2, char* line3, char* line4,
                          int& currentLogNumber) const;
    
private:
    AccelManager* accel;
    StorageManager* storage;
    
    float calculatedLogLine;
    int currentLogLine;
    
    // Buffers pour l'affichage (2 entrées visibles)
    char ligne1[LOG_PSEUDO_LEN];
    char ligne2[LOG_PSEUDO_LEN];
    char ligne3[LOG_PSEUDO_LEN];
    char ligne4[LOG_PSEUDO_LEN];
    
    bool reading;
    
    // Helpers
    void updateScroll();
    void readToLine(int targetLine);
};

#endif // LOGBOOK_READER_H
