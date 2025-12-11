/**
 * @file DisplayManager.h
 * @brief Gestionnaire de l'écran OLED SSD1306
 */

#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

class DisplayManager {
public:
    DisplayManager();
    
    // Initialisation
    bool begin();
    
    // Contrôle de base
    void clear();
    void show();
    void clearAndShow();
    
    // Accès direct (pour cas spéciaux)
    void setCursor(int x, int y) { display.setCursor(x, y); }
    void println(const char* text = "") { display.println(text); }
    void print(const char* text) { display.print(text); }
    
    // Pages complètes
    void showWelcomePage(int pageNumber);
    void showKonamiProgress(int etapeCode, int niveauAide);
    void showCongratulations();
    void showUsernameInput(const char* affichage, const char* username);
    void showLogEntry(const char* ligne1, const char* ligne2, 
                      const char* ligne3, const char* ligne4, 
                      int logNumber);
    void showDeviceInfo(const char* ipAddress);
    void showCountdown(int secondsLeft);
    void showWaitMessage(const char* message);
    
    // Animations
    void playSuccessAnimation();
    
    // Dimensions
    int getWidth() const { return SCREEN_WIDTH; }
    int getHeight() const { return SCREEN_HEIGHT; }
    
private:
    Adafruit_SSD1306 display;
    
    // Helpers privés
    void printCentered(const char* text, int y);
    void drawSeparatorLine();
};

#endif // DISPLAY_MANAGER_H
