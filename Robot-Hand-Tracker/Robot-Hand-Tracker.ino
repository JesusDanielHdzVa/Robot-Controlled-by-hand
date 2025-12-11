#include <AFMotor.h>
#include <SoftwareSerial.h>

SoftwareSerial miBT(A0, A1); 

// Configurar los motores (los mios estan asi porque los conecte alrevez)
AF_DCMotor motor1(1);
AF_DCMotor motor2(4);
AF_DCMotor motor3(3);
AF_DCMotor motor4(2);

char comando;           
const int velocidad = 200; 

void setup() {
  Serial.begin(9600); 
  
  miBT.begin(9600); 
  Serial.println("Arduino listo. Esperando comandos por Bluetooth en A0/A1...");

  motor1.setSpeed(velocidad);
  motor2.setSpeed(velocidad);
  motor3.setSpeed(velocidad);
  motor4.setSpeed(velocidad);
  
  detenerMotores();
}

void loop() {
  if (miBT.available() > 0) {
    
    comando = miBT.read(); 
    
    Serial.print("Recibido: ");
    Serial.println(comando);
    
    switch (comando) {
      case 'F': avanzar(); break;
      case 'B': retroceder(); break;
      case 'L': girarIzquierda(); break;
      case 'R': girarDerecha(); break;
      case 'S': detenerMotores(); break;
    }
  }
}

// --- FUNCIONES DE CONTROL (Iguales que antes) ---

void avanzar() {
  motor1.run(FORWARD); motor2.run(FORWARD);
  motor3.run(FORWARD); motor4.run(FORWARD);
}

void retroceder() {
  motor1.run(BACKWARD); motor2.run(BACKWARD);
  motor3.run(BACKWARD); motor4.run(BACKWARD);
}

void girarDerecha() {
  motor1.run(FORWARD); motor2.run(FORWARD);
  motor3.run(BACKWARD); motor4.run(BACKWARD);
}

void girarIzquierda() {
  motor1.run(BACKWARD); motor2.run(BACKWARD);
  motor3.run(FORWARD); motor4.run(FORWARD);
}

void detenerMotores() {
  motor1.run(RELEASE); motor2.run(RELEASE);
  motor3.run(RELEASE); motor4.run(RELEASE);
}