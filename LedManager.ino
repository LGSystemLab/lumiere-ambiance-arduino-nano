//*****************************************************************************************//
//                            LED cuisine Information and Tests
//                                Ludovic GAUTHIER, May 2016
//*****************************************************************************************//
 
// Build 1
// r1 160508 - initial build 
//*****************************************************************************************//
#define build 1
#define revision 1
//*****************************************************************************************//

#define pinLED 5                    // Pin pour les LED
#define pinPIR 2                    // Pin pour le capteur PIR
#define pinRelais 11                // Pin pour le relais

#define DELAI_LED_ALLUMEE 30*1000    // Temps d'éclairage des LED en ms

int pirState = LOW;                 // Mémorisation de l'état du capteur PIR
unsigned long _il_tempsDepart = 0;  // Temps écoulé depuis le démarrage de l'arduino nano

const byte TENSION_MAX = 255*3/3.3; // 3.3V pour nano, 5v pour UNO

//*****************************************************************************************
//                                      Initial Setup{
//*****************************************************************************************//  
void setup() 
{
  // Open serial communications and wait for port to open:
  Serial.begin(9600); 
  
  Serial.println(F("*************************************************************************"));
  Serial.println(F("Titre:    LED cuisine Info et Tests"));
  Serial.print(F("File:     ")); Serial.println(__FILE__); 
  Serial.print(F("Build:    ")); Serial.print(build);     Serial.print(F(".")); Serial.println(revision);
  Serial.print(F("Compile:  ")); Serial.print(__TIME__);  Serial.print(F(", "));   Serial.println(__DATE__);
  Serial.print(F("Free RAM: ")); Serial.print(freeRam()); Serial.println(F("B\r\n"));
  Serial.println(F("*************************************************************************"));

  Serial.println(F("\nInitialisation..."));
  Serial.println(F("************"));  
  Serial.println(F("Arduino Nano"));  
  Serial.println(F("************"));

  Serial.println(F("\nEclairage d'ambiance de la cuisine\n"));    

  Serial.println(F("On patiente 5 secondes"));
  delay(5000);
  
  Serial.println(F(""));
  Serial.println(F("Connection du capteur PIR"));
  Serial.println(F(""));
  
  Serial.println(F("***********************"));
  Serial.println(F("*     GND DATA VCC    *"));
  Serial.println(F("*      .    .   .     *"));
  Serial.println(F("*                     *"));
  Serial.println(F("*                     *"));
  Serial.println(F("*      O        O     *"));
  Serial.println(F("*    Timer    Sensi   *"));
  Serial.println(F("***********************"));
  Serial.println(F(""));

  Serial.print(F("On calibre le capteur PIR "));
  
  for(int i = 0; i =0;i--)
  {
    Serial.print(j);
    Serial.print(F(" "));
    
    analogWrite(pinLED, j);
    delay(20);
    
    Serial.println(Easing(i));
    
    j=Easing(i);
  }
}

//*****************************************************************************************//
//                                      MAIN LOOP
//*****************************************************************************************//
void loop() 
{ 
  int val = digitalRead(pinPIR);
  
  Serial.print("val=");
  Serial.print(val);
  Serial.print(" pirState=");
  Serial.print(pirState);
  Serial.println("");

  // Si un mouvement est déjà signalé
  // et que le temps max d'allumage n'est pas dépassé
if (pirState == HIGH && millis() - _il_tempsDepart < DELAI_LED_ALLUMEE)
   {
    Serial.println(F(" Pause 1s"));    
    delay(1000);

    // A chaque nouveau mouvement on retarde le chrono
    if (val == HIGH) 
    { 
      _il_tempsDepart = millis();
    } 
  }
  else
  {    
    // Un mouvement est signalé
    if (val == HIGH) 
    {            
      // C'est le premier signalement  
      if (pirState == LOW) 
      {
        // On vient de détecter un mouvement
        Serial.println("Mouvement détecté!");
        // On mémorise la détection de mouvement
        pirState = HIGH;
        // On allume le ruban à LED
        Serial.println(F("Allume LED"));
        allumeLED(); 
        delay(2000);
        // On allume la lampe de la vitrine
        digitalWrite(pinRelais, HIGH);
        // On mémorise le dernier mouvement  
        _il_tempsDepart = millis();  
      }
    } 
    else 
    {
      // Un mouvement était signalé
      if (pirState == HIGH)
      {
        Serial.println("Alerte terminée !");
        Serial.println(F("Eteint LED"));
        // On éteint la lampe de la vitrine
        digitalWrite(pinRelais, LOW);  
        delay(2000);
        // On éteint le ruban à LED
        eteintLED();  
        // We only want to print on the output change, not state
        pirState = LOW;        
      }
    }
  
    digitalWrite(4, pirState);
  }
}

// ********************************************************************************** //
//                              OPERATION ROUTINES
// ********************************************************************************** //
// FREERAM: Returns the number of bytes currently free in RAM  
int freeRam(void) 
{
  extern int  __bss_end, *__brkval; 
  int free_memory; 
  if((int)__brkval == 0) {
    free_memory = ((int)&free_memory) - ((int)&__bss_end); 
  } 
  else {
    free_memory = ((int)&free_memory) - ((int)__brkval); 
  }
  return free_memory; 
}