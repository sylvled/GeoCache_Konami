/**
 * @file StorageManager.h
 * @brief Gestionnaire du stockage SPIFFS pour le logbook
 */

#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include <FS.h>
#include <SPIFFS.h>
#include "config.h"

class StorageManager {
public:
    // Structure pour une entrée de log
    struct LogEntry {
        char date[LOG_DATE_LEN];        // "DD/MM/YYYY"
        char pseudo[LOG_PSEUDO_LEN];    // Pseudo du joueur
        int duration;                    // Durée en secondes
        float temperature;               // Température
        char time[LOG_TIME_LEN];        // "HH:MM:SS"
        
        LogEntry() : duration(0), temperature(0.0) {
            date[0] = '\0';
            pseudo[0] = '\0';
            time[0] = '\0';
        }
    };
    
    StorageManager();
    
    // Initialisation
    bool begin();
    
    // Montage/démontage
    bool isMounted() const { return mounted; }
    void end();
    
    // Écriture
    bool appendLog(const LogEntry& entry);
    
    // Lecture
    bool openForReading();
    bool readNextLog(LogEntry& entry);
    bool seekToStart();
    void closeReading();
    
    // Informations
    size_t getTotalSpace() const;
    size_t getUsedSpace() const;
    
    // Debug
    void listFiles() const;
    
private:
    bool mounted;
    File readFile;
    
    // Helpers
    String entryToCSV(const LogEntry& entry) const;
    bool parseCSVLine(const String& line, LogEntry& entry);
};

#endif // STORAGE_MANAGER_H
