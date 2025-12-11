/**
 * @file DisplayManager.cpp
 * @brief Implémentation du gestionnaire d'écran OLED
 */

#include "DisplayManager.h"

DisplayManager::DisplayManager() 
    : display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET) {
}

bool DisplayManager::begin() {
    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        DEBUG_PRINTLN("SSD1306 allocation failed");
        return false;
    }
    
    display.setTextSize(TEXT_SIZE_NORMAL);
    display.setTextColor(SSD1306_WHITE);
    display.cp437(true);
    display.clearDisplay();
    display.display();
    
    return true;
}

void DisplayManager::clear() {
    display.clearDisplay();
}

void DisplayManager::show() {
    display.display();
}

void DisplayManager::clearAndShow() {
    display.clearDisplay();
    display.display();
}

void DisplayManager::showWelcomePage(int pageNumber) {
    clear();
    display.setCursor(0, 0);
    display.println(); // Ligne vide
    
    switch(pageNumber) {
        case 0:
            display.println("Felicitations! vous");
            display.println("avez decouvert");
            display.println("ce geocache.");
            break;
        case 1:
            display.println("Mais pour remplir");
            display.println("le log, il faut");
            display.println("trouver le code.");
            break;
        case 2:
            display.println("Ce geocache se nomme");
            display.println("    KONAMI CODE     ");
            display.println("Il y a une raison...");
            break;
        case 3:
            display.println("Aucune aide ne sera ");
            display.println("fournie pendant 5   ");
            display.println("minutes. Puis toutes");
            break;
        case 4:
            display.println("les 5 minutes, une  ");
            display.println("petite aide arrive. ");
            display.println("Si vous ne voulez");
            break;
        case 5:
            display.println("pas d'aide, reposez ");
            display.println("le geocache a sa    ");
            display.println("place et reprenez-le");
            break;
        case 6:
            display.println("Maintenant, a vous !");
            display.println("Ca commence au  ");
            display.println("prochain ecran...");
            break;
    }
    
    show();
}

void DisplayManager::showKonamiProgress(int etapeCode, int niveauAide) {
    clear();
    display.setCursor(0, 0);
    
    display.println("Geocaching - GCA1RZ4");
    display.setTextSize(TEXT_SIZE_LARGE);
    display.println("KONAMICODE");
    display.setTextSize(TEXT_SIZE_NORMAL);
    
    switch (niveauAide) {
        case 0:
            display.println("A vous de jouer...");
            break;
            
        case 1:
            if (etapeCode == 0) {
                display.println("On repart au debut");
            } else {
                display.print("Etape Num");
                display.write(130); // Caractère °
                display.print("ro : ");
                display.println(etapeCode);
            }
            break;
            
        case 2:
            display.println("Bougez selon le code");
            break;
            
        case 3:
            if (etapeCode == 0) {
                display.println("Bougez selon le code");
            } else {
                display.print("Etape Num");
                display.write(130);
                display.print("ro : ");
                display.println(etapeCode);
            }
            break;
            
        case 4:
        default:
            // Aide détaillée
            switch (etapeCode) {
                case 0: display.println("En haut, franchement"); break;
                case 1: display.println("Encore, la meme"); break;
                case 2: display.println("En bas, franchement"); break;
                case 3: display.println("Encore, la meme"); break;
                case 4: display.println("A gauche, pareil"); break;
                case 5: display.println("A droite, cette fois"); break;
                case 6: display.println("A gauche, encore"); break;
                case 7: display.println("A droite, encore"); break;
                case 8: display.println("Appuyez sur B"); break;
                case 9: display.println("Enfin, appuyez sur A"); break;
            }
            break;
    }
    
    show();
}

void DisplayManager::showCongratulations() {
    clear();
    display.setCursor(0, 0);
    display.println(); // Ligne vide
    display.print("Felicitations, vous  avez resolu le       Geocache !");
    show();
}

void DisplayManager::showUsernameInput(const char* affichage, const char* username) {
    clear();
    display.setTextSize(TEXT_SIZE_NORMAL);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    
    display.println(affichage);
    display.println();
    display.println();
    display.println(username);
    
    show();
}

void DisplayManager::showLogEntry(const char* ligne1, const char* ligne2,
                                   const char* ligne3, const char* ligne4,
                                   int logNumber) {
    clear();
    display.setCursor(0, 0);
    
    // Première entrée
    if (logNumber == 0) {
        // Rien (première ligne vierge)
    } else if (logNumber == 1) {
        display.print("FTF : ");
    } else if (logNumber == 2) {
        display.print("STF : ");
    } else {
        display.print("Log: ");
        display.print(logNumber);
        display.print(" - ");
    }
    
    display.println(ligne1);
    display.println(ligne2);
    
    // Ligne de séparation
    drawSeparatorLine();
    
    // Deuxième entrée
    if (logNumber == 0) {
        display.print("FTF : ");
    } else if (logNumber == 1) {
        display.print("STF : ");
    } else {
        display.print("Log: ");
        display.print(logNumber + 1);
        display.print(" - ");
    }
    
    display.println(ligne3);
    display.println(ligne4);
    
    show();
}

void DisplayManager::showDeviceInfo(const char* ipAddress) {
    clear();
    display.setCursor(0, 0);
    display.println("Mode developpeur");
    display.print("OK. Ip:");
    display.println(ipAddress);
    show();
}

void DisplayManager::showCountdown(int secondsLeft) {
    clear();
    display.setTextSize(TEXT_SIZE_NORMAL);
    display.setCursor(0, 0);
    display.println("Ne bougez plus !");
    
    display.setTextSize(TEXT_SIZE_XLARGE);
    display.setCursor(SCREEN_WIDTH / 2 - 6, SCREEN_HEIGHT - 21);
    display.println(secondsLeft);
    
    display.setTextSize(TEXT_SIZE_NORMAL);
    show();
}

void DisplayManager::showWaitMessage(const char* message) {
    clear();
    display.setCursor(0, 0);
    display.println(message);
    show();
}

void DisplayManager::playSuccessAnimation() {
    clear();
    
    // Animation de cercles concentriques (5 fois)
    for (int a = 0; a < 5; a++) {
        for (int16_t i = 0; i < max(SCREEN_WIDTH, SCREEN_HEIGHT) / 2; i += 2) {
            display.drawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, i, SSD1306_WHITE);
            display.display();
            delay(1);
        }
        delay(50);
        display.clearDisplay();
    }
    
    display.setTextSize(TEXT_SIZE_NORMAL);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
}

void DisplayManager::printCentered(const char* text, int y) {
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
    display.setCursor((SCREEN_WIDTH - w) / 2, y);
    display.print(text);
}

void DisplayManager::drawSeparatorLine() {
    display.drawLine(0, (SCREEN_HEIGHT - 1) / 2, 
                     SCREEN_WIDTH - 8, (SCREEN_HEIGHT - 1) / 2, 
                     SSD1306_WHITE);
}
