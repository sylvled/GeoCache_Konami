/**
 * @file StorageManager.cpp
 * @brief Implémentation du gestionnaire de stockage
 */

#include "StorageManager.h"

StorageManager::StorageManager() 
    : mounted(false) {
}

bool StorageManager::begin() {
    if (!SPIFFS.begin()) {
        DEBUG_PRINTLN("SPIFFS Mount failed");
        mounted = false;
        return false;
    }
    
    DEBUG_PRINTLN("SPIFFS Mount successful");
    mounted = true;
    return true;
}

void StorageManager::end() {
    if (readFile) {
        readFile.close();
    }
    SPIFFS.end();
    mounted = false;
}

bool StorageManager::appendLog(const LogEntry& entry) {
    if (!mounted) {
        DEBUG_PRINTLN("SPIFFS not mounted");
        return false;
    }
    
    File file = SPIFFS.open(LOG_FILE, FILE_APPEND);
    if (!file) {
        DEBUG_PRINTLN("Failed to open file for appending");
        return false;
    }
    
    // Convertir l'entrée en CSV et écrire
    String csvLine = entryToCSV(entry);
    file.println(csvLine);
    
    file.close();
    return true;
}

bool StorageManager::openForReading() {
    if (!mounted) {
        DEBUG_PRINTLN("SPIFFS not mounted");
        return false;
    }
    
    // Fermer le fichier précédent si ouvert
    if (readFile) {
        readFile.close();
    }
    
    readFile = SPIFFS.open(LOG_FILE, FILE_READ);
    if (!readFile) {
        DEBUG_PRINTLN("Failed to open file for reading");
        return false;
    }
    
    return true;
}

bool StorageManager::readNextLog(LogEntry& entry) {
    if (!readFile || !readFile.available()) {
        return false;
    }
    
    String line = readFile.readStringUntil('\n');
    return parseCSVLine(line, entry);
}

bool StorageManager::seekToStart() {
    if (!readFile) {
        return false;
    }
    
    readFile.seek(0);
    return true;
}

void StorageManager::closeReading() {
    if (readFile) {
        readFile.close();
    }
}

size_t StorageManager::getTotalSpace() const {
    if (!mounted) return 0;
    return SPIFFS.totalBytes();
}

size_t StorageManager::getUsedSpace() const {
    if (!mounted) return 0;
    return SPIFFS.usedBytes();
}

void StorageManager::listFiles() const {
    if (!mounted) {
        DEBUG_PRINTLN("SPIFFS not mounted");
        return;
    }
    
    File root = SPIFFS.open("/");
    File file = root.openNextFile();
    
    while (file) {
        DEBUG_PRINT("  FILE: ");
        DEBUG_PRINT(file.name());
        DEBUG_PRINT("  SIZE: ");
        DEBUG_PRINTLN(file.size());
        file = root.openNextFile();
    }
}

String StorageManager::entryToCSV(const LogEntry& entry) const {
    String csv = "";
    csv += entry.date;
    csv += ";";
    csv += entry.pseudo;
    csv += ";";
    csv += String(entry.duration);
    csv += ";";
    csv += String(entry.temperature, 2);
    csv += ";";
    csv += entry.time;
    csv += ";";
    return csv;
}

bool StorageManager::parseCSVLine(const String& line, LogEntry& entry) {
    if (line.length() == 0) {
        return false;
    }
    
    int idx = 0;
    int fieldIdx = 0;
    int lastIdx = 0;
    
    // Parser le CSV manuellement
    while (idx <= line.length() && fieldIdx < 5) {
        if (idx == line.length() || line[idx] == ';') {
            String field = line.substring(lastIdx, idx);
            
            switch (fieldIdx) {
                case 0: // Date
                    strncpy(entry.date, field.c_str(), LOG_DATE_LEN - 1);
                    entry.date[LOG_DATE_LEN - 1] = '\0';
                    break;
                case 1: // Pseudo
                    strncpy(entry.pseudo, field.c_str(), LOG_PSEUDO_LEN - 1);
                    entry.pseudo[LOG_PSEUDO_LEN - 1] = '\0';
                    break;
                case 2: // Durée
                    entry.duration = field.toInt();
                    break;
                case 3: // Température
                    entry.temperature = field.toFloat();
                    break;
                case 4: // Heure
                    strncpy(entry.time, field.c_str(), LOG_TIME_LEN - 1);
                    entry.time[LOG_TIME_LEN - 1] = '\0';
                    break;
            }
            
            fieldIdx++;
            lastIdx = idx + 1;
        }
        idx++;
    }
    
    return fieldIdx >= 2; // Au moins date et pseudo
}
