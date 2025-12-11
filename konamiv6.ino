
// Code développeur : AA BB BB BB AB AB A
// konami code : haut haut bas bas gauche droite gauche droite B A

// TODO :
// Gestion de l'extinction automatique si décroché
// Information sur la batterie et prévenir le propriétaire
//


// sur la puce chinoise WROOM : board Node32S / NODE MCU32S
// pour avoir le formatage de mémoire : prendre ESP32 DEV Module




/***************************************************************************
  Example sketch for the MPU9250_WE library

  This sketch shows how to obtain raw accleration data and g values from
  the MPU9250.

  For further information visit my blog:

  https://wolles-elektronikkiste.de/mpu9250-9-achsen-sensormodul-teil-1  (German)
  https://wolles-elektronikkiste.de/en/mpu9250-9-axis-sensor-module-part-1  (English)

***************************************************************************/
// pour la video :

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels




// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library.
// On an arduino UNO:       A4(SDA), A5(SCL)
// On an arduino MEGA 2560: 20(SDA), 21(SCL)
// On an arduino LEONARDO:   2(SDA),  3(SCL), ...
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); // initialise l'objet display


// pour l'accelerometre

#include <MPU9250_WE.h>
#include <Wire.h>
#include <stdlib.h>
#include <string.h>
#include "FS.h"
#include <SPIFFS.h>
//#include <TimeLib.h>
#include <Time.h>
//#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>
#include "RTClib.h"






#include <SimpleFTPServer.h>

#define MPU9250_ADDR 0x68   // adresse IIC du mpu9500
#define TABLEAU 80          // Taille du tableau qui supporte la moyenne
#define TRIGGER 4500        // hauteur de la zone neutre. toute accélération qui dépasse cette taille (en accélération du mpu9500 déclenche le mouvement)
#define DURATIONX 450       // Durée du mouvement standard (accélération ET décélération). Pendant ce temps, on ne cherche plus à détecter cet axe)
#define DURATIONY 0         // Durée du mouvement standard (accélération ET décélération). Pendant ce temps, on ne cherche plus à détecter cet axe)
#define DURATIONZ 450       // Durée du mouvement standard (accélération ET décélération). Pendant ce temps, on ne cherche plus à détecter cet axe)



// pour le score


#define LONGUEURECRAN 20
#define MAXUSERNAMELENGTH 21  // 20 caractères plus le \0 de fin qu'il ne faut JAMAIS effacer au risque de lire / écrire dans la zone au dela de la chaine.
#define ACCELERATOR 1500 // plus la valeur est haute plus le défilement est lent.
#define FREEZONE 4


// pour le GPS
// #define INTERVALLE_GPS 10
//SmartDelay Gps_Delay(INTERVALLE_GPS * 1000000);



int j ;
float StartingCar = 15 ; //  Lettre P pour que Pseudo soit écrit directement
float CalculatedLogLine = 1 ; //  La valeur qui est calculée par le Roll
int CurrentLogLine = 0 ;  // la position exacte en entière dans le fichier

int PositionUserName = 0 ;
char Alphabet[] = "         ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789_!&()+-/*<=>?@# FIN           " ;  // pour que le Starting Car à 0 fasse commencer par le P de pseudo
char UserName[MAXUSERNAMELENGTH] = "PSEUDO" ;
char Affichage[LONGUEURECRAN + 1] ; // contient la chaine de car qui s'affiche dynamiquement à l'écran
float Pitch ;
float Roll ;
int Phase = 0;


//Score file
//char DateLog[10 + 1] ;
//char PseudoLog[20 + 1] ;
char Ligne1[20 + 1] ;
char Ligne2[20 + 1] ;
char Ligne3[20 + 1] ;
char Ligne4[20 + 1] ;





// Pour les bouttons
const int  TouchPinA = 4;  // Pin GPIO 15 pour le touch B
const int  TouchPinB = 15; // Pin GPIO 15 pour le touch B

int TouchAStatut = 0;         // Etat du capteur Touch A
int LastTouchAStatut = 0;     // Etat précédent du capteur Touch A
int TouchBStatut = 0;         // Etat du capteur Touch B
int LastTouchBStatut = 0;     // Etat précédent du capteur Touch B

File fichier_csv;



/* There are several ways to create your MPU9250 object:
   MPU9250_WE myMPU9250 = MPU9250_WE()              -> uses Wire / I2C Address = 0x68
   MPU9250_WE myMPU9250 = MPU9250_WE(MPU9250_ADDR)  -> uses Wire / MPU9250_ADDR
   MPU9250_WE myMPU9250 = MPU9250_WE(&wire2)        -> uses the TwoWire object wire2 / MPU9250_ADDR
   MPU9250_WE myMPU9250 = MPU9250_WE(&wire2, MPU9250_ADDR) -> all together
   Successfully tested with two I2C busses on an ESP32
*/
//MPU9250_WE myMPU9250 = MPU9250_WE(MPU9250_ADDR);
MPU9250_WE myMPU9250 = MPU9250_WE(0x69);

// Variables
unsigned long MyTimeNow;
unsigned long MyTimeBefore;
int NiveauAide = 0;
float AccelerateX [TABLEAU] ;
float AccelerateY [TABLEAU] ;
float AccelerateZ [TABLEAU] ;

//unsigned long MyTimeDuration;
int Compteur = 0;
int CompteurAvant = TABLEAU - 1 ;
int i ;

int EtapeCode = 0 ;
int Developpeur = 0 ;

float MoyenneX = 0 ;
float MoyenneY = 0 ;
float MoyenneZ = 0 ;


float SommeX ;
float SommeY ;
float SommeZ ;

boolean ActivatedX = true ;
boolean ActivatedY = true ;
boolean ActivatedZ = true ;

int AvantStatutX = 0 ;  // les valeurs sont initialement notées stables et dans la tranche neutre de mouvement
int AvantStatutY = 0 ;
int AvantStatutZ = 0 ;

int MaintenantStatutX = 0 ;  // les valeurs sont initialement notées stables et dans la tranche neutre de mouvement
int MaintenantStatutY = 0 ;
int MaintenantStatutZ = 0 ;

unsigned long TimerX ;
unsigned long TimerY ;
unsigned long TimerZ ;

int startline = 0 ;

int TailleAlphabet = strlen(Alphabet) ;


// static const int RXPin = 17, TXPin = 16;
// static const uint32_t GPSBaud = 9600;

// The TinyGPSPlus object
// TinyGPSPlus gps;

// The serial connection to the GPS device
// SoftwareSerial ss(RXPin, TXPin);




// declaration pour le RTC DS3231
RTC_DS3231 rtc;






void setup() {


  // Set the baud rate for the SoftwareSerial object
  //  ss.begin(GPSBaud);

  Serial.begin(115200);


  //delay(2000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    // for (;;); // Don't proceed, loop forever
  }

  Wire.begin();
  if (!myMPU9250.init()) {
    Serial.println("MPU9250 does not respond");
  }
  else {
    Serial.println("MPU9250 is connected");
  }
  delay(2000) ;
  Serial.println("passé par là");


  rtc.begin();



  // initialisation des touch en entrée
  pinMode(TouchPinA, INPUT);
  pinMode(TouchPinB, INPUT);

  myMPU9250.setSampleRateDivider(5);
  myMPU9250.setAccRange(MPU9250_ACC_RANGE_2G);
  myMPU9250.enableAccDLPF(true);
  myMPU9250.setAccDLPF(MPU9250_DLPF_6);


  // on initialise le array avec les valeurs de la premiere mesure de ACCRAW
  // pour accélérer la mise en moyenne du tableau

  xyzFloat accRaw = myMPU9250.getAccRawValues();

  for (i = 0; i < TABLEAU; i++)
  {
    AccelerateX[i] = accRaw.x ;
    AccelerateY[i] = accRaw.y ;
    AccelerateZ[i] = accRaw.z ;
  }
  // on initialise les sommes avec la valeur de la somme du tableau pour chaque xyz. ainsi, les moyennes sont à peu près justes dès le premier calcul dans le loop().

  SommeX = TABLEAU * accRaw.x ;
  SommeY = TABLEAU * accRaw.y ;
  SommeZ = TABLEAU * accRaw.z ;



  // On initialise l'écran, et pour chaque étape du code, on donne la situation
  display.clearDisplay();
  display.setTextSize(1);      // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE); // Draw white text
  display.setCursor(0, 0);     // Start at top-left corner
  display.cp437(true);         // Use full 256 char 'Code Page 437' font


  // pour la gestion du score


  // section spiffs
  // Pour pouvoir accéder aux fichiers stockés dans la zone SPIFFS, il faut initialiser la librairie
  if (!SPIFFS.begin())
  {
    // Serious problem
    Serial.println("SPIFFS Mount failed, serious pproblem");
  } else {
    Serial.println("SPIFFS Mount succesfull");
  }




  Phase += 1 ;


}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// Phases :
// Phase 1 : Affichage du message de bienvenue
// phase 2 : Konami Code
// phase 3 : Félicitations et explications
// Phase 4 : Saisie du username
// Phase 5 : Saisie de la date (fait automatiquement par le RTC. Si le RTC est nul, alors une date débile est inscrite. On ne bloque pas la saisie du logbook)
// Phase 6 : Enregistrement du score dans le fichier
// Phase 7 : Parcourir le Log Book
// Phase 8 : Mode développeur



void loop() {



  if (Phase == 1) {





    // Message de bienvenue

    //
    display.clearDisplay();
    display.setCursor(0, 0);

    display.println();
    display.println("Felicitations! vous");
    display.println("avez decouvert");
    display.println("ce geocache.") ;

    display.display() ;
    AttendreToucheB("B pour continuer.") ;

    //////////////////

    display.clearDisplay();
    display.setCursor(0, 0);

    display.println();
    display.println("Mais pour remplir");
    display.println("le log, il faut");
    display.println("trouver le code.") ;

    display.display() ;
    AttendreToucheB("B pour continuer.") ;

    //////////////////

    display.clearDisplay();
    display.setCursor(0, 0);

    display.println();
    display.println("Ce geocache se nomme");
    display.println("    KONAMI CODE     ");
    display.println("Il y a une raison...");

    display.display() ;
    AttendreToucheB("B pour continuer.") ;


    //////////////////


    display.clearDisplay();
    display.setCursor(0, 0);

    display.println();
    display.println("Aucune aide ne sera ");
    display.println("fournie pendant 5   ");
    display.println("minutes. Puis toutes");

    display.display() ;
    AttendreToucheB("B pour continuer.") ;

    //////////////////



    display.clearDisplay();
    display.setCursor(0, 0);

    display.println();
    display.println("les 5 minutes, une  ");
    display.println("petite aide arrive. ");
    display.println("Si vous ne voulez");

    display.display() ;
    AttendreToucheB("B pour continuer.") ;

    //////////////////

    display.clearDisplay();
    display.setCursor(0, 0);

    display.println();
    display.println("pas d'aide, reposez ");
    display.println("le geocache a sa    ");
    display.println("place et reprenez-le");

    display.display() ;
    AttendreToucheB("B pour continuer.") ;

    //////////////////


    display.clearDisplay();
    display.setCursor(0, 0);

    display.println();
    display.println("Maintenant, a vous !");
    display.println("Ca commence au  ");
    display.println("prochain ecran...");

    display.display() ;
    AttendreToucheB("B pour continuer.") ;

    //////////////////



    for (i = 5; i > 0 ; i--) {
      display.clearDisplay();
      display.setTextSize(1);      // Normal 1:1 pixel scale
      display.setCursor(0, 0);
      display.println("Ne bougez plus !") ;
      display.setTextSize(3);      // Normal 1:1 pixel scale
      display.setCursor(SCREEN_WIDTH / 2 - 6, SCREEN_HEIGHT - 21 );
      display.println(i);
      display.display();
      delay(1000);
    }
    display.setTextSize(1);      // Normal 1:1 pixel scale

    /*
      print 5
      print 4
      print 3
      print 2
      print 1


    */
    display.clearDisplay();
    display.display() ;


    Phase += 1 ;

    MyTimeBefore = millis(); // Le moment où on a commencé à jouer.

  }






  if (Phase == 2) {

    //    if (
    //    DateTime now = rtc.now();
    //    Serial.println(millis());
    //    Serial.println(now.day());
    //    Serial.print("EtapeCode : ");
    //    Serial.println(EtapeCode);

    //    Serial.print("EtapeDeveloppeur : ");
    //    Serial.println(Developpeur);

    xyzFloat accRaw = myMPU9250.getAccRawValues();

    // Section sur les calculs de X





    // on retire l'ancienne valeur du X pour calculer la moyenne dans un second temps puis on rajoute la nouvelle valeur.
    SommeX = SommeX - AccelerateX[Compteur] + accRaw.x ;
    MoyenneX = SommeX / TABLEAU ;
    AccelerateX[Compteur] = accRaw.x ;

    if (abs(accRaw.x - MoyenneX) < TRIGGER)
    {
      // L'accélération est dans le neutre et on repasse en MaintenantStatutX = 0.
      MaintenantStatutX = 0;
    }

    // On détermine s'il y a eu changement de statut sur l'acclélération, mais seulement si on est sortie de la temporisation

    if (ActivatedX == true) {
      if (AvantStatutX == 0) {

        if (accRaw.x > (MoyenneX + TRIGGER)) {
          TimerX = millis() ;
          MaintenantStatutX = 1 ;
          ActivatedX = false ;   // on annule les prochaines fois où ca déclenche : on a déjà pris la valeur une fois.
          switch (EtapeCode) {
            case 5:
            case 7:
              EtapeCode += 1;

              break;
            default:
              EtapeCode = 0 ;
          }
        }
        else if (accRaw.x < (MoyenneX - TRIGGER)) {
          TimerX = millis() ;
          MaintenantStatutX = -1 ;
          ActivatedX = false ;   // on annule les prochaines fois où ca déclenche : on a déjà pris la valeur une fois.
          switch (EtapeCode) {
            case 4:
            case 6:
              EtapeCode += 1;
              break;
            default:
              EtapeCode = 0 ;
          }

        }

      }
    }
    else {
      if ((millis() - TimerX) > DURATIONX) {
        ActivatedX = true ;   // Si on dépasse la durée standard prévue d'un mouvement sur l'axe, on peut relancer la détection
      }
    }

    AvantStatutX = MaintenantStatutX ;







    // Section sur les calculs de Y


    // on retire l'ancienne valeur du Y pour calculer la moyenne dans un second temps puis on rajoute la nouvelle valeur.
    SommeY = SommeY - AccelerateY[Compteur] + accRaw.y ;
    MoyenneY = SommeY / TABLEAU ;

    AccelerateY[Compteur] = accRaw.y ;

/*
Serial.print("X : ");
Serial.println(accRaw.x);
Serial.print("Y : ");
Serial.println(accRaw.y);
Serial.print("Z : ");
Serial.println(accRaw.z);



      DateTime now = rtc.now();

      Serial.print(now.day());
      Serial.print('/');
      Serial.print(now.month());
      Serial.print('/');
      Serial.println(now.year());
*/


    if (abs(accRaw.y - MoyenneY) > TRIGGER)
    {
      // quelle que soit la direction du Y, si on dépasse le seuil, c'est KO.
      EtapeCode = 0;  // on a fait une erreur de manip et fait un mouvement non autorisé. On repart au début. aucun mouvement sur Y n'est autorisé.
    }






    // Section sur les calculs de Z


    // on retire l'ancienne valeur du Z pour calculer la moyenne dans un second temps puis on rajoute la nouvelle valeur.
    SommeZ = SommeZ - AccelerateZ[Compteur] + accRaw.z ;
    MoyenneZ = SommeZ / TABLEAU ;
    AccelerateZ[Compteur] = accRaw.z ;

    if (abs(accRaw.z - MoyenneZ) < TRIGGER)
    {
      // L'accélération est dans le neutre et on repasse en MaintenantStatutZ = 0.
      MaintenantStatutZ = 0;
    }

    // On détermine s'il y a eu changement de statut sur l'acclélération, mais seulement si on est sortie de la temporisation

    if (ActivatedZ == true) {
      if (AvantStatutZ == 0) {

        if (accRaw.z > (MoyenneZ + TRIGGER)) {
          TimerZ = millis() ;
          MaintenantStatutZ = 1 ;
          ActivatedZ = false ;   // on annule les prochaines fois où ca déclenche : on a déjà pris la valeur une fois.
          switch (EtapeCode) {
            case 0:
            case 1:
              EtapeCode += 1;
              break;
            default:
              EtapeCode = 0;
          }
        }
        else if (accRaw.z < (MoyenneZ - TRIGGER)) {
          TimerZ = millis() ;
          MaintenantStatutZ = -1 ;
          ActivatedZ = false ;   // on annule les prochaines fois où ca déclenche : on a déjà pris la valeur une fois.
          switch (EtapeCode) {
            case 2:
            case 3:
              EtapeCode += 1;
              break;
            default:
              EtapeCode = 0 ;
          }

        }

      }
    }
    else {
      if ((millis() - TimerZ) > DURATIONZ) {
        ActivatedZ = true ;   // Si on dépasse la durée standard prévue d'un mouvement sur l'axe, on peut relancer la détection
      }
    }

    AvantStatutZ = MaintenantStatutZ ;




    // Section sur le bouton A
    TouchAStatut = digitalRead(TouchPinA);



    // detection du front montant de A

    // Comparaison avec l'état précédent
    if (TouchAStatut != LastTouchAStatut) {
      if (TouchAStatut == HIGH) {
        // si l'etat est HIGH, alors le touch vient d'etre appuyé
        switch (EtapeCode) {
          case 9:
          case 4 :
            Phase += 1 ;
            break;
          default:
            EtapeCode = 0 ;
        }
        switch (Developpeur) {
          case 0 :
          case 1 :
          case 8 :
          case 10 :

            Developpeur += 1;
            break ;
          case 12 :
            Phase = 99 ; //phase du développeur
            break ;
          default :
            Developpeur = 0;
        }




      }
      // Enregister l'état actuel dans l'ancien état pour la prochaine boucle
      LastTouchAStatut = TouchAStatut;
    }






    // Section sur le bouton B
    TouchBStatut = digitalRead(TouchPinB);



    // detection du front montant de B

    // Comparaison avec l'état précédent
    if (TouchBStatut != LastTouchBStatut) {
      if (TouchBStatut == HIGH) {
        // si l'etat est HIGH, alors le touch vient d'etre appuyé
        switch (EtapeCode) {
          case 8:
            EtapeCode += 1;
            break;
          default:
            EtapeCode = 0 ;
        }
        switch (Developpeur) {
          case 2 :
          case 3 :
          case 4 :
          case 5 :
          case 6 :
          case 7 :
          case 9 :
          case 11 :
            Developpeur += 1;
            break ;
          default :
            Developpeur = 0;
        }
        // ajouter une mode triche : on passe directement à la saisie du code
        // mode triche pratique en mode breadboard pour tester.
      }
      // Enregister l'état actuel dans l'ancien état pour la prochaine boucle
      LastTouchBStatut = TouchBStatut;
    }


    display.clearDisplay();
    display.setCursor(0, 0);


    display.println("Geocaching - GCA1RZ4") ;
    display.setTextSize(2);      // Normal 1:1 pixel scale
    display.println("KONAMICODE") ;
    display.setTextSize(1);      // Normal 1:1 pixel scale


    /*
         Serial.println("millis / MyTimeBefor :");
         Serial.println(millis());
         Serial.println(MyTimeBefore);
    */

    NiveauAide = int((millis() - MyTimeBefore) / 300000);

    switch (NiveauAide) {

      case 0 :

        display.println("A vous de jouer...");
        break;

      case 1 :

        switch (EtapeCode) {
          case 0:
            display.println("On repart au debut") ;
            break;
          default:
            display.print("Etape Num");
            display.write(130);
            display.print("ro : ");
            display.println(EtapeCode);
            break;
        }

      case 2 :
        display.println("Bougez selon le code");
        break;

      case 3 :
        if (EtapeCode == 0) {
          display.println("Bougez selon le code");
        } else
        { display.print("Etape Num");
          display.write(130);
          display.print("ro : ");
          display.println(EtapeCode);
        }
        break;
      //     case 5 :
      //       display.println("Tricher:ABBAABBABABA");
      //       break;
      case 4 :
        switch (EtapeCode) {
          case 0:
            display.println("En haut, franchement");
            break;
          case 1:
            display.println("Encore, la meme");
            break;
          case 2:
            display.println("En bas, franchement");
            break;
          case 3:
            display.println("Encore, la meme");
            break;
          case 4:
            display.println("A gauche, pareil");
            break;
          case 5:
            display.println("A droite, cette fois");
            break;
          case 6:
            display.println("A gauche, encore");
            break;
          case 7:
            display.println("A droite, encore");
            break;
          case 8:
            display.println("Appuyez sur B");
            break;
          case 9:
            display.println("Enfin, appuyez sur A");
            break;
          default:
            break;
        }
    }



    //    if ( (millis() - MyTimeBefore)  > 300000) { // 5 minutes sont passées, on aide un peu.

    //switch (EtapeCode) {
    //       case 0:
    //         display.println("Allez, on recommence.") ;
    //        break;
    //      default:
    //      display.print("Etape Num");
    //       display.write(130);
    //      display.print("ro : ");
    //       display.println(EtapeCode);
    //  }
    //    } else
    //    {
    //      display.println("A vous de jouer...");
    //    }

    display.display();



    Compteur += 1 ;
    Compteur %= TABLEAU ;
    CompteurAvant += 1 ;
    CompteurAvant %= TABLEAU ;    // les modulos pour le tableau de la moyenne. Une fois à la fin du tableau, on revient au début


    delay(10);
  }



  if (Phase == 3)  {

    display.clearDisplay();

    for (int a = 0; a < 5; a++) {

      for (int16_t i = 0; i < max(display.width(), display.height()) / 2; i += 2) {
        display.drawCircle(display.width() / 2, display.height() / 2, i, SSD1306_WHITE);
        display.display();
        delay(1);
      }

      delay (50);
      display.clearDisplay();

    }

    display.setTextSize(1);      // Normal 1:1 pixel scale
    display.setTextColor(SSD1306_WHITE); // Draw white text
    display.setCursor(0, 0);     // Start at top-left corner
    //display.cp437(true);         // Use full 256 char 'Code Page 437' font


    display.clearDisplay();
    // display.setTextSize(1);      // Normal 1:1 pixel scale
    display.setCursor(0, 0);     // Start at top-left corner
    display.println() ; // pour sauter la ligne jaune
    display.print("Felicitations, vous  avez resolu le       Geocache !") ;
    display.display();

    AttendreToucheB("B pour la suite") ;

    display.clearDisplay();

    //  display.setTextSize(1);      // Normal 1:1 pixel scale
    display.setCursor(0, 0);     // Start at top-left corner
    display.println() ; // pour sauter la ligne jaune
    display.print("Voici venu le moment de loguer.") ;
    display.display();


    AttendreToucheB("B pour la suite") ;

    display.clearDisplay();
    // display.setTextSize(1);      // Normal 1:1 pixel scale
    display.setCursor(0, 0);     // Start at top-left corner
    display.println() ; // pour sauter la ligne jaune
    display.print("Ici, pas de papier,  pas de stylo. Mais unlogbook electronique.") ;
    display.display();


    AttendreToucheB("B pour la suite") ;

    display.clearDisplay();
    display.setCursor(0, 0);     // Start at top-left corner
    display.println() ; // pour sauter la ligne jaune
    display.print("Incliner le GC pour  defiler les lettres. A recule. B avance.") ;
    display.display();


    AttendreToucheB("B pour la suite") ;

    Phase += 1 ;
  }


  if (Phase == 4)  {


    //////////////////////////////////////////////////////////////////////////////////////////////////////////
    // on a fait toutes les étapes et on passe à la gestion du score
    //////////////////////////////////////////////////////////////////////////////////////////////////////////

    // on commence par prendre l'inclinaison et changer la position de départ de la ligne alphabet en conséquence.

    Pitch = myMPU9250.getPitch() ;
    if (abs(Pitch) > FREEZONE) {
      //    StartingCar += (Pitch / ACCELERATOR) ; // Une ligne pour régler le scroll

      if (Pitch > 0) {
        StartingCar += (Pitch * Pitch / ACCELERATOR) ; // Une ligne pour régler le scroll
      }
      else
      {
        StartingCar -= (Pitch * Pitch / ACCELERATOR) ; // Une ligne pour régler le scroll
      }
      if (StartingCar < 0) {
        StartingCar = 0;

      }

      if (StartingCar > (TailleAlphabet - LONGUEURECRAN)) {
        //if (int(StartingCar) > (TailleAlphabet - LONGUEURECRAN)) {
        StartingCar = TailleAlphabet - LONGUEURECRAN;



      }
    }

    //////////////////////////////////////////////////////////////////////////////////////////////////////////
    // ensuite, on génère la ligne à afficher (qui va scroller en fonction de l'angle)
    //////////////////////////////////////////////////////////////////////////////////////////////////////////


    // initialisation de la chaine qui s'affiche. Une moitié avec l'Alphabet. Un groupe de 5 caracteres pour la lettre isolée (et pour le (FIN) ) puis
    // une nouvelle boucle pour afficher la fin.

    //partie Gauche de Affichage

    for ( j = 0; j < 9 ; ++j) {
      Affichage[j] = Alphabet[(j + int(StartingCar))] ;
    }



    //partie centrale / milieu
    Affichage[9] = '(';
    Affichage[13] = ')';


    if (StartingCar >= 53) {
      Affichage[10] = 'F';
      Affichage[11] = 'I';
      Affichage[12] = 'N';

    } else {


      Affichage[10] = ' ';
      Affichage[11] = Alphabet[(9 + int(StartingCar))];
      Affichage[12] = ' ';

    }
    // partie droite de l'affichage

    for ( j = 14; j <= LONGUEURECRAN ; ++j) {
      Affichage[j] = Alphabet[(j - 4 + int(StartingCar))] ;
    }



    // dès qu'un angle est pris, on recalcule la chaine en ajoutant une lettre du côté qui penche et en retirant de l'autre.
    // ou on fait starting car += 1 (ou -=1)

    // On positionne toujours le username avec la lettre choisie. Mais si StartingCar >= 53, on est à la fin.
    // dans ce cas, on met un \0 sur le dernier caractere et on sort

    if (StartingCar >= 53) {
      UserName[PositionUserName] = '\0' ;
    } else {
      UserName[PositionUserName] = Affichage[11] ;
    }


    //////////////////////////////////////////////////////////////////////////////////////////////////////////
    // maintenant, on va vérifier les touches A et B pour déplacer le caractère qui change dans le username //
    //////////////////////////////////////////////////////////////////////////////////////////////////////////





    TouchAStatut = digitalRead(TouchPinA);
    TouchBStatut = digitalRead(TouchPinB);


    // detection du front montant de A --> on décrémente la position

    // Comparaison avec l'état précédent
    if (TouchAStatut != LastTouchAStatut) {
      // if the state has changed, increment the counter
      if (TouchAStatut == HIGH) {
        // si l'etat est HIGH, alors le touch vient d'etre appuyé et on incrémente la position du username
        PositionUserName -= 1 ;
        if (PositionUserName < 0) {
          PositionUserName = 0 ;
        }
      }
      // Enregister l'état actuel dans l'ancien état pour la prochaine boucle
      LastTouchAStatut = TouchAStatut;
    }


    // detection du front montant de B --> on incrémente la position

    // Comparaison avec l'état précédent
    if (TouchBStatut != LastTouchBStatut) {
      // if the state has changed, increment the counter
      if (TouchBStatut == HIGH) {
        // si l'etat est HIGH, alors le touch vient d'etre appuyé et on incrémente la position du username
        PositionUserName += 1 ;
        // si le bouton est appuyé et que nous sommes sur FIN, on passe à la suite.
        if (StartingCar >= 53) {
          Phase += 1 ;
          // on attend la redescente du bouton pour continuer
          while (   TouchBStatut == HIGH) {
            TouchBStatut = digitalRead(TouchPinB);
          }

        }
        if (PositionUserName > MAXUSERNAMELENGTH) {
          PositionUserName = MAXUSERNAMELENGTH ;
        }

      }
      // Enregister l'état actuel dans l'ancien état pour la prochaine boucle
      LastTouchBStatut = TouchBStatut;
    }


    display.clearDisplay();
    display.setTextSize(1);      // Normal 1:1 pixel scale
    display.setTextColor(SSD1306_WHITE); // Draw white text
    display.setCursor(0, 0);     // Start at top-left corner
    //    display.cp437(true);         // Use full 256 char 'Code Page 437' font

    display.println(Affichage);
    display.println();
    display.println();
    display.println(UserName);

    display.display () ;

  }

  if (Phase == 5) {
    // Selection de la date non nécessaire, car le RTC est présent.


    Phase += 1 ;
  }


  if (Phase == 6) {


    fichier_csv = SPIFFS.open("/data.csv", FILE_APPEND) ; // pour ajouter en fin de fichier

    if (!fichier_csv) {
      Serial.println("Failed to open file for reading");
    }
    else {


      /*

        fichier_csv.print(day()) ;

            fichier_csv.print('/') ;
            fichier_csv.print(month()) ;
            fichier_csv.print('/') ;
            fichier_csv.print(year()) ;
            fichier_csv.print('/') ;
      */

      DateTime now = rtc.now();

      fichier_csv.print(now.day());
      fichier_csv.print('/');
      fichier_csv.print(now.month());
      fichier_csv.print('/');
      fichier_csv.print(now.year());

      fichier_csv.print(';') ;
      fichier_csv.print(UserName) ;
      fichier_csv.print(';') ;
      fichier_csv.print(int((millis() - MyTimeBefore) / 1000)) ; // durée de la partie en seconde (y compris la saisie du score)
      fichier_csv.print(';') ;
      fichier_csv.print(myMPU9250.getTemperature()) ;
      fichier_csv.print(';') ;
      fichier_csv.print(now.hour());
      fichier_csv.print(':');
      fichier_csv.print(now.minute());
      fichier_csv.print(':');
      fichier_csv.print(now.second());
      fichier_csv.print(';') ;
      //fichier_csv.print(rtc.getTemperature());
      fichier_csv.print(';') ;



      fichier_csv.println("");
    }

    fichier_csv.close () ;

    display.clearDisplay();
    display.setCursor(0, 0);     // Start at top-left corner
    display.println();
    display.println("Log bien inscrit.") ;
    display.println("Si fini: remettre le") ;
    display.println("geocache en place.") ;
    display.display() ;

    AttendreToucheB("B : Lire le logbook") ;

    Phase += 1;


    // Enregistrement des infos dans le fichier
  }

  if (Phase == 7) {

    display.clearDisplay();
    display.setCursor(0, 0);     // Start at top-left corner
    display.println() ;
    display.println("Inclinez le GC pour") ;
    display.println("defiler le LogBook.") ;
    AttendreToucheB("B pour la suite") ;
    display.clearDisplay();
    display.setCursor(0, 0);     // Start at top-left corner
    display.println() ;
    display.println("Avant de partir : ") ;
    display.println("Raccrocher le GC") ;
    display.println("a sa place.") ;
    AttendreToucheB("B pour la suite") ;
    display.clearDisplay();
    display.setCursor(0, 0);     // Start at top-left corner
    display.println() ;
    display.println("S'il est bien") ;
    display.println("en place, l'ecran") ;
    display.println("s'eteindra.") ;
    AttendreToucheB("B pour la suite") ;
    display.clearDisplay() ;
    display.display();  // pas besoin de le faire apres : l'écran sera vide jusqu'à l'écriture du premier log
    display.setCursor(0, 0);     // Start at top-left corner


    fichier_csv = SPIFFS.open("/data.csv"); // lecture seule par defaut
    if (!fichier_csv) {
      Serial.println("Failed to open file for reading");
    } else {
      Serial.println("OK to open file for reading");
    }

    //seul moyen de sortir du logbook, c'est d'eteindre. le file.close sur un open en Read Only n'est donc pas nécessaire.

    myMPU9250.autoOffsets(); // nécessaire pour que le roll ne soit pas n'importe quoi et qu'il soit environ calé à 0
    while (1) {

      Roll  = myMPU9250.getRoll();
      if (abs(Roll) > FREEZONE) {
        if (Roll > 0) {
          CalculatedLogLine += (Roll * Roll / (ACCELERATOR )) ; // Une ligne pour régler le scroll
        }
        else
        {
          CalculatedLogLine -= (Roll * Roll / (ACCELERATOR )) ; // Une ligne pour régler le scroll
        }
        if (CalculatedLogLine < 0) {
          CalculatedLogLine = 0;
        }
        // Parcours du logbook
      }

      /*      Serial.print("roll:");
            Serial.println(Roll);
            Serial.print(",CalcLL:");
            Serial.println(CalculatedLogLine);
            Serial.print(",CurrentLogLine:");
            Serial.println(CurrentLogLine);
      */
      /*      Serial.print("Current / Calculated ");
            Serial.print(CurrentLogLine);
            Serial.print(" - ");
            Serial.println(CalculatedLogLine);
      */

      if (CurrentLogLine > int(CalculatedLogLine))
      {
        CurrentLogLine = 0 ;  // on peut pas revenir en arrière d'une ligne dans le fichier : les lignes ne sont pas egales en taille
        //on peut juste revenir au début du fichier et demander à relire jusqu'à la ligne précédente
        fichier_csv.seek(0); // on revient au début du fichier et on nettoie les lignes
      }


      for (i = CurrentLogLine ; i < (int(CalculatedLogLine)) ; i++) {
        if (fichier_csv.available() > 0) { // si on n'est pas arrivé au bout du fichier
          if (i != 0) {
            strcpy(Ligne1, Ligne3) ;
            strcpy(Ligne2, Ligne4) ;
          }   // on ne copie pas si on est au début. Pas de raison de copier du vide et on évite le doublon de premier log affiché en cas de retour arriere
          else {
            // si on est au début, on efface la premiere ligne

            for (j = 0; j < sizeof(Ligne1); j++) {
              Ligne1[j] = '\0' ;
            }
            for (j = 0; j < sizeof(Ligne2); j++) {
              Ligne2[j] = '\0' ;
            }

          }


          /*
                    Serial.print("Ligne1 : ") ;
                    Serial.println(Ligne1);
                    Serial.print("Ligne2 : ") ;
                    Serial.println(Ligne2);
          */


          String DateLog = fichier_csv.readStringUntil(';');  // ";" character is discarded from buffer
          String PseudoLog = fichier_csv.readStringUntil(';');  // ";" character is discarded from buffer

          fichier_csv.readStringUntil('\n');  // pour lire la fin de ligne et discarder le reste (durée et température)

          for (j = 0; j < sizeof(Ligne3); j++) {
            Ligne3[j] = DateLog[j] ;
          }
          for (j = 0; j < sizeof(Ligne4); j++) {
            Ligne4[j] = PseudoLog[j] ;
          }
          display.clearDisplay();
          display.setCursor(0, 0);     // Start at top-left corner
          switch (CurrentLogLine) {
            case 0 :
              break;
            case 1 :
              display.print("FTF : ");
              break;
            case 2 :
              display.print("STF : ");
              break;
            default :
              display.print("Log: ");
              display.print(CurrentLogLine);
              display.print(" - ");
          }
          display.println(Ligne1) ;
          display.println(Ligne2) ;
          display.drawLine(0, (display.height() - 1) / 2, (display.width() - 8) , (display.height() - 1) / 2, SSD1306_WHITE);



          switch (CurrentLogLine) {
            case 0 :
              display.print("FTF : ");
              break;
            case 1 :
              display.print("STF : ");
              break;
            default :
              display.print("Log: ");
              display.print(CurrentLogLine + 1);
              display.print(" - ");
          }

          display.println(Ligne3) ;
          display.println(Ligne4) ;
          //display.display() ;
        }
        else { // on dépasse la fin de fichier et on évite d'envoyer trop loin le compteur CalculatedLogLine pour revenir en arrière sans délais

          CalculatedLogLine = CurrentLogLine ;
        }



        CurrentLogLine = int(CalculatedLogLine) ;
      }
      display.display() ;


    }
  }
  if (Phase == 99) {

    display.clearDisplay();
    display.setCursor(0, 0);     // Start at top-left corner
    display.println("Mode developpeur");
    display.display();

    Serial.println("Developpeur");

    const char* ssid = "Panoptes 2.4G";
    const char* password = "GrenouilleRougeQuiGonfle";


    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    while (WiFi.waitForConnectResult() != WL_CONNECTED) {
      display.println("Pas de Wifi ici.");
      display.display();
      delay(5000);
      //ESP.restart();
    }

    ArduinoOTA
    .onStart([]() {
      String type;
      if (ArduinoOTA.getCommand() == U_FLASH)
        type = "sketch";
      else // U_SPIFFS
        type = "filesystem";

      // NOTE: if updating SPIFFS this would be the place to unmount SPIFFS using SPIFFS.end()
      display.clearDisplay();
      display.setCursor(0, 0);     // Start at top-left corner
      display.println("Start updating " + type);
      display.display() ;
      Serial.println("Start updating " + type);
    })
    .onEnd([]() {
      display.clearDisplay();
      display.setCursor(0, 0);     // Start at top-left corner
      display.println("\nEnd");
      display.display() ;
      Serial.println("\nEnd");
    })
    .onProgress([](unsigned int progress, unsigned int total) {
      display.clearDisplay();
      display.setCursor(0, 0);     // Start at top-left corner
      display.println();
      display.print("Progress: ");
      display.println(int(progress / (total / 100)));
      display.print("disk:");
      display.println(ESP.getFreeSketchSpace());
      display.display() ;
      Serial.printf("Progress: %u%%\r", (progress / (total / 100)));
    })
    .onError([](ota_error_t error) {
      Serial.printf("Error[%u]: ", error);
      if (error == OTA_AUTH_ERROR) Serial.println("Auth Failed");
      else if (error == OTA_BEGIN_ERROR) Serial.println("Begin Failed");
      else if (error == OTA_CONNECT_ERROR) Serial.println("Connect Failed");
      else if (error == OTA_RECEIVE_ERROR) Serial.println("Receive Failed");
      else if (error == OTA_END_ERROR) Serial.println("End Failed");
    });

    ArduinoOTA.begin();
    display.print("OK. Ip:");
    display.println(WiFi.localIP());
    display.display();
    Serial.println("Ready");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());


    FtpServer ftpSrv;   //set #define FTP_DEBUG in ESP8266FtpServer.h to see ftp verbose on serial
    ftpSrv.begin("user", "password");
    Serial.println("Ftp server started!");


    while (1) {
      // le OTA est monté et on peut aussi lancer les diags, ce que fera ce script : faire le arduinoOTA handle et lancer le menu diagnostic
      ArduinoOTA.handle();
      ftpSrv.handleFTP();

  delay(10000);

xyzFloat accRawDeveloppeur = myMPU9250.getAccRawValues();
    // Lecture des valeurs de l'accéléromètre

    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("AccX: ");
    display.println(accRawDeveloppeur.x);
    display.print("AccY: ");
    display.println(accRawDeveloppeur.y);
    display.print("AccZ: ");
    display.println(accRawDeveloppeur.z);
    display.display();

      
    }







  }
}


void AttendreToucheB(String titre) {
  display.setCursor(0, 0);     // Start at top-left corner
  if (titre) {
    display.println(titre) ;
  } else {

    display.println("B pour la suite.") ;
  }
  display.display() ;

  while (1) {
    // Section sur le bouton B
    LastTouchBStatut = TouchBStatut;
    TouchBStatut = digitalRead(TouchPinB);

    // detection du front montant de B

    if (TouchBStatut == LOW) {
      if (LastTouchBStatut == HIGH) {
        // si l'etat est LOW, alors le touch vient d'etre relaché et on peut passer à la suite.
        LastTouchBStatut = TouchBStatut;
        break;
      }
    }
  }
}


/*
  fichier_csv = SPIFFS.open("/data.csv", FILE_WRITE); //mode append
  fichier_csv.println ("44866;pseudo1;182;26");
  fichier_csv.println ("44867;pseudo2;183;27");
  fichier_csv.println ("44868;pseudo3;184;28");
  fichier_csv.println ("44869;pseudo4;185;29");
  fichier_csv.println ("44870;pseudo5;186;30");
  fichier_csv.println ("44871;pseudo6;187;31");
  fichier_csv.println ("44872;pseudo7;188;32");
  fichier_csv.println ("44873;pseudo8;189;33");
  fichier_csv.println ("44874;pseudo9;190;34");
  fichier_csv.println ("44875;pseudo10;191;35");
  fichier_csv.println ("44876;pseudo11;192;36");
  fichier_csv.println ("44877;pseudo12;193;37");
  fichier_csv.println ("44878;pseudo13;194;38");
  fichier_csv.println ("44879;pseudo14;195;39");
  fichier_csv.println ("44880;pseudo15;196;40");
  fichier_csv.println ("44881;pseudo16;197;41");
  fichier_csv.println ("44882;pseudo17;198;42");
  fichier_csv.println ("44883;pseudo18;199;43");
  fichier_csv.println ("44884;pseudo19;200;44");
  fichier_csv.close() ;

  fichier_csv = SPIFFS.open("/data.csv"); // lecture seule par defaut
  if (!fichier_csv) {
  Serial.println("Failed to open file for reading");
  }

  int line_count = 0;
  while (fichier_csv.available()) {
  String line = fichier_csv.readStringUntil('\n');  // \n character is discarded from buffer
  line_count++;
  Serial.print("Line ");
  Serial.print(line_count);
  Serial.print(": ");
  Serial.println(line);
  }
*/


/*
   Fileseek
   /
*/
