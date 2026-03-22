#include "HX711.h"

const int pinDT = A1;
const int pinReloj = A0;
HX711 balanza;

// ⚠️ ¡ESTE ES EL NÚMERO MÁGICO QUE DEBERÁS AJUSTAR! ⚠️
// Es el "Factor de Escala". Cada celda de carga tiene uno diferente.
// Empezaremos con un valor de prueba.
float factorCalibracion = 400000.0; 

void setup() {
  Serial.begin(9600);
  balanza.begin(pinDT, pinReloj);
  
  Serial.println("Calculando el cero (Tara)... No pongas peso.");
  delay(2000); // Esperamos a que la celda se estabilice
  
  balanza.tare(); // Le decimos que el peso actual (vacío) es 0 kg
  
  // Le aplicamos el factor de conversión a kilos
  balanza.set_scale(factorCalibracion); 
  
  Serial.println("¡Listo! Empezando a tomar lecturas.");
  Serial.println("--------------------------------------------------");
}

void loop() {
  if (balanza.is_ready()) {
    // 1. Obtener el peso en Kilogramos (promedio de 5 lecturas para más precisión)
    float peso_kg = balanza.get_units(5);
    
    // 2. Calcular el voltaje simulado para cumplir con la guía (1 V/kg)
    float voltaje_simulado = peso_kg * 1.0; 
    
    // 3. Mostrar los resultados en el Monitor Serie
    Serial.print("Peso Real: ");
    Serial.print(peso_kg, 3); // Muestra 3 decimales
    Serial.print(" kg");
    
    Serial.print("\t | Voltaje (V): ");
    Serial.print(voltaje_simulado, 3); // Muestra 3 decimales
    Serial.println(" V");
    
  } else {
    Serial.println("Error: HX711 no responde.");
  }
  
  delay(1000); // Esperar 1 segundo
}