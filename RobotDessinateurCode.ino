#include <AccelStepper.h>
#include <math.h>
#include <SoftwareSerial.h>
#include <Servo.h>
Servo Sv;


#define MAXSPEED_RD 6000 // Pour avoir un mouvement plus "fluide"
SoftwareSerial BT(10,11); // RX, TX

#define ACCELERATION_RD 4000
#define DRIVER AccelStepper::DRIVER
/* Stepper motor pins*/
#define X_DIR_PIN 5 //D5 UNO
#define X_STEP_PIN 2 //D2 UNO
#define Y_DIR_PIN 6 //D6 UNO
#define Y_STEP_PIN 3 //D3 UNO
#define Z_DIR_PIN 7 //D7 UNO
#define Z_STEP_PIN 4 //D4 UNO
// outputs psk cet des tensions de sortie le 5v sors de l'arduino vers le moteur 
//decaler les impulsions , 2 bobines puisq ya 4 files chaque 1 a deux files entré et sortie
#define XYZ_EN_PIN 8 //D8 UNO
#define DRIVER AccelStepper::DRIVER

AccelStepper X_stepper(DRIVER, X_STEP_PIN, X_DIR_PIN);
AccelStepper Y_stepper(DRIVER, Y_STEP_PIN, Y_DIR_PIN);
AccelStepper Z_stepper(DRIVER, Z_STEP_PIN, Z_DIR_PIN);



void setup() 
{

Sv.attach(9);
Sv.write(45);
 Serial.begin(9600);
  BT.begin(9600);
  pinMode(XYZ_EN_PIN,OUTPUT);
 /* Disable Stepper Drivers*/ 
digitalWrite(XYZ_EN_PIN,HIGH);// Low Level Enable

pinMode(XYZ_EN_PIN,OUTPUT);
 /* Disable Stepper Drivers*/ 
digitalWrite(XYZ_EN_PIN,HIGH);// Low Level Enable

X_stepper.setMaxSpeed(MAXSPEED_RD);
X_stepper.setAcceleration(ACCELERATION_RD);

Y_stepper.setMaxSpeed(MAXSPEED_RD);
Y_stepper.setAcceleration(ACCELERATION_RD);

Z_stepper.setMaxSpeed(MAXSPEED_RD);
Z_stepper.setAcceleration(ACCELERATION_RD);

}




void loop() {
digitalWrite(XYZ_EN_PIN,LOW);
   
   if (BT.available()) {
    char receivedChar = BT.read();
    Sv.write(20);
    delay(750);
      // Attendre un moment avant de dessiner la prochaine forme
     switch (receivedChar) {
    case 'r':
      drawCircle(360); 
      break;
    case 't':
      drawTriangle(400); 
      break;
    case 'c':
      drawSquare(400); 
      break;
    case 'o':
      drawTriangleInsideCircle(160); 
      break;
   
   
   }
  }
  Sv.write(45);

 
}

void Rotate(int deg)
{
  long  angle_steps = 22.8 * deg;
        X_stepper.move(angle_steps);// Cette fonction dit au moteur de se déplacer d'un certain nombre de pas relatifs par rapport à sa position actuelle.
        Y_stepper.move(angle_steps);
        Z_stepper.move(angle_steps);
        do {           
             X_stepper.run();
             Y_stepper.run();
             Z_stepper.run();
            }
       while(!(X_stepper.distanceToGo() == 0 && Y_stepper.distanceToGo() == 0 && Z_stepper.distanceToGo() == 0));
}

// Conversion des millimètres en pas
long mmToSteps(float mm) {
  return mm * 1600 / 220;
}

// *********************************** Fonction pour dessiner un carré *********************************
void drawSquare(float sideLength) {
  long steps = mmToSteps(sideLength);
   long steps2 = mmToSteps(5);
  // Mouvement horizontal selon l'axe X et Z
  X_stepper.move(steps);   
  Z_stepper.move(-steps);   
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
  

  // Tourner à droite (mouvement vertical selon l'axe Y)
    delay(500);
   Sv.write(45);
    X_stepper.move(-steps2);   
  Z_stepper.move(steps2);   
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
   Rotate(89);
  Sv.write(20);
  delay(500);
  // Déplacer le long du deuxième côté du carré (mouvement horizontal)
  X_stepper.move(steps + 10);        // Revenir à la position d'origine sur l'axe X
  Z_stepper.move(-steps + 10);        // Revenir à la position d'origine sur l'axe Z
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
  

  // Tourner à droite à nouveau (mouvement vertical selon l'axe Y)
    delay(500);
   Sv.write(45);
    X_stepper.move(-steps2);   
  Z_stepper.move(steps2);   
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
    Rotate(89);
 Sv.write(20);
 delay(500);
    X_stepper.move(steps + 10);    // Déplacer l'axe X vers la droite
  Z_stepper.move(-steps + 10);   // Déplacer l'axe Z vers le bas (selon la configuration)
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
  
    delay(500);
 Sv.write(45);
  X_stepper.move(-steps2);   
  Z_stepper.move(steps2);   
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
  Rotate(89);
   Sv.write(20);
   delay(500);
   X_stepper.move(steps + 10);        // Revenir à la position d'origine sur l'axe X
  Z_stepper.move(-steps + 10);        // Revenir à la position d'origine sur l'axe Z
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
  
    delay(500);
   Sv.write(45);
    X_stepper.move(-steps2);   
  Z_stepper.move(steps2);   
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
  Rotate(89);
   Sv.write(20);
   delay(500);
       X_stepper.stop();
  Y_stepper.stop();
  Z_stepper.stop();
}


// ********************************************Fonction pour dessiner un rectangle********************************************
void drawRectangle(float width, float height) {
long widthSteps = mmToSteps(width);
  long heightSteps = mmToSteps(height);
  digitalWrite(XYZ_EN_PIN,LOW);
  // Mouvement horizontal selon l'axe X et Z
  X_stepper.move(widthSteps);    // Déplacer l'axe X vers la droite
  Z_stepper.move(-widthSteps);   // Déplacer l'axe Z vers le bas (selon la configuration)
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }

  // Tourner à droite (mouvement vertical selon l'axe Y)
   Rotate(90);
 

  // Déplacer le long du deuxième côté du carré (mouvement horizontal)
  X_stepper.move(heightSteps);        // Revenir à la position d'origine sur l'axe X
  Z_stepper.move(-heightSteps);        // Revenir à la position d'origine sur l'axe Z
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }

  // Tourner à droite à nouveau (mouvement vertical selon l'axe Y)
    Rotate(90);

    X_stepper.move(widthSteps);    // Déplacer l'axe X vers la droite
  Z_stepper.move(-widthSteps);   // Déplacer l'axe Z vers le bas (selon la configuration)
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }

  Rotate(90);
   X_stepper.move(heightSteps);        // Revenir à la position d'origine sur l'axe X
  Z_stepper.move(-heightSteps);        // Revenir à la position d'origine sur l'axe Z
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
       X_stepper.stop();
       Y_stepper.stop();
       Z_stepper.stop();
  
  }

// ****************************************Fonction pour dessiner un triangle**************************************************
void drawTriangle(float sideLength) {

  long steps = mmToSteps(sideLength);

  X_stepper.move(steps);    
  Z_stepper.move(-steps);   
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
 delay(500);
 Sv.write(45);
   Rotate(119);
    delay(500);
 Sv.write(20);
   X_stepper.move(steps);        // Revenir à la position d'origine sur l'axe X
   Z_stepper.move(-steps);        // Revenir à la position d'origine sur l'axe Z
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }

    delay(500);
 Sv.write(45);
   Rotate(119);
    delay(500);
 Sv.write(20);
    X_stepper.move(steps+5);    // Déplacer l'axe X vers la droite
    Z_stepper.move(-steps+5);   // Déplacer l'axe Z vers le bas (selon la configuration)
  while (X_stepper.distanceToGo() != 0 || Z_stepper.distanceToGo() != 0) {
    X_stepper.run();
    Z_stepper.run();
  }
   delay(500);
 Sv.write(45);
   Rotate(119);
    delay(500);
 Sv.write(20);
   X_stepper.stop();
  Y_stepper.stop();
  Z_stepper.stop();
 
}


// *****************************Fonction pour dessiner un cercle*********************************

 
void drawCircle(int deg) {
    long angle_steps = 35 * deg; // 2PI r* (1600/220)/360)
 
    X_stepper.move(angle_steps);
    Z_stepper.move(angle_steps);
    Y_stepper.move(0); // Position initiale du moteur Y

    while(!(X_stepper.distanceToGo() == 0 && Z_stepper.distanceToGo() == 0 )) {
        X_stepper.run();
        Z_stepper.run();
        
    }

    
}


// Fonction pour dessiner un triangle à l'intérieur d'un cercle
 void drawTriangleInsideCircle(float radius) 
 {
  long angle_steps = 38 * 360; // 2PI r* (1600/220)/360)
 
    X_stepper.move(angle_steps);
    Z_stepper.move(angle_steps);
    Y_stepper.move(0); // Position initiale du moteur Y

    while(!(X_stepper.distanceToGo() == 0 && Z_stepper.distanceToGo() == 0 )) {
        X_stepper.run();
        Z_stepper.run();
        
    }
     X_stepper.stop();
    Z_stepper.stop();
    Y_stepper.stop();
   
 Rotate(-28);
 drawTriangle(281);


 
 }
