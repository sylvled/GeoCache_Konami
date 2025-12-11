/**
 * @file GameStateMachine.h
 * @brief Machine à états principale du jeu Konami Geocache
 */

#ifndef GAME_STATE_MACHINE_H
#define GAME_STATE_MACHINE_H

#include "config.h"
#include "DisplayManager.h"
#include "AccelManager.h"
#include "ButtonManager.h"
#include "StorageManager.h"
#include "RTCManager.h"
#include "KonamiDetector.h"
#include "UsernameInput.h"
#include "LogbookReader.h"

class GameStateMachine {
public:
    GameStateMachine();
    
    // Initialisation
    bool begin();
    
    // Mise à jour principale (à appeler dans loop)
    void update();
    
    // État actuel
    GamePhase getCurrentPhase() const { return currentPhase; }
    
private:
    // Managers hardware
    DisplayManager display;
    AccelManager accel;
    ButtonManager buttons;
    StorageManager storage;
    RTCManager rtc;
    
    // Composants logiques
    KonamiDetector konami;
    UsernameInput usernameInput;
    LogbookReader logbookReader;
    
    // État
    GamePhase currentPhase;
    unsigned long gameStartTime;
    
    // Phases
    void phaseWelcome();
    void phaseKonamiCode();
    void phaseCongratulations();
    void phaseUsernameInput();
    void phaseDateSelection();
    void phaseSaveLog();
    void phaseReadLogbook();
    void phaseDevMode();
    
    // Helpers
    void transitionTo(GamePhase newPhase);
    void waitForButtonB(const char* message = nullptr);
    void showCountdown();
    void showWelcomeMessages();
    void showCongratsMessages();
    void showLogInstructions();
};

#endif // GAME_STATE_MACHINE_H
