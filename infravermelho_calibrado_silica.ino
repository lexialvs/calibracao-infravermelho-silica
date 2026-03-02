// ====== CONFIGURAÇÕES ======
const int pinSensor = A0;       // pino de leitura do sensor
const float R = 270.0;          // resistor (ohms)
const float Tmin = 0.0;         // temperatura mínima correspondente a 4 mA
const float Tmax = 1200.0;      // temperatura máxima correspondente a 20 mA
const float Imin = 4.0;         // corrente mínima em mA
const float Imax = 20.0;        // corrente máxima em mA
// ====== CALIBRAÇÃO (SÍLICA) ======
// Da sua curva (imagem): T_IR = 0.79 * T_real + 7.68
// Inversa (para obter T_real): T_real = (T_IR - 7.68) / 0.79
const float CAL_INTERCEPT = 7.68;  // termo +7.68 (vai subtrair na inversa)
const float CAL_SLOPE     = 0.79;  // coeficiente angular (divide na inversa)
// ================================
bool rodando = false;          
unsigned long tempoInicial = 0;
unsigned long tempoPausado = 0;
void setup() {
 Serial.begin(9600);
 Serial.println("===== SENSOR 4-20mA - COMANDOS =====");
 Serial.println("Digite:");
 Serial.println("'s' para START");
 Serial.println("'p' para PAUSE");
 Serial.println("'r' para RESET");
 Serial.println("-------------------------------------");
}
void loop() {
 // --- Leitura dos comandos via Serial ---
 if (Serial.available() > 0) {
   char comando = Serial.read();
   comando = tolower(comando);
   if (comando == 's') {
     if (!rodando) {
       rodando = true;
       tempoInicial = millis() - tempoPausado;
       Serial.println("▶️  Medição INICIADA");
     }
   }
   else if (comando == 'p') {
     if (rodando) {
       rodando = false;
       tempoPausado = millis() - tempoInicial;
       Serial.println("⏸️  Medição PAUSADA");
     }
   }
   else if (comando == 'r') {
     rodando = false;
     tempoInicial = 0;
     tempoPausado = 0;
     Serial.println("🔄  Medição RESETADA");
   }
 }
 // --- Leitura e exibição dos dados ---
 if (rodando) {
   int leituraADC = analogRead(pinSensor);
   float tensao = leituraADC * (5.0 / 1023.0);
   float correnteA = tensao / R;
   float corrente_mA = correnteA * 1000.0;
   // Temperatura "crua" (modelo ideal do sensor)
   float tempIR = (corrente_mA - Imin) * (Tmax - Tmin) / (Imax - Imin) + Tmin;
   if (tempIR < 0) tempIR = 0;
   // Temperatura corrigida pela calibração da sílica:
   // T_real = (T_IR - 7.68) / 0.79
   float tempCorrigida = (tempIR - CAL_INTERCEPT) / CAL_SLOPE;
   if (tempCorrigida < 0) tempCorrigida = 0;
   unsigned long tempoAtual = (millis() - tempoInicial) / 1000;
   Serial.print("Tempo: ");
   Serial.print(tempoAtual);
   Serial.print(" s | Tensao: ");
   Serial.print(tensao, 3);
   Serial.print(" V | Corrente: ");
   Serial.print(corrente_mA, 2);
   Serial.print(" mA | T_IR (crua): ");
   Serial.print(tempIR, 1);
   Serial.print(" °C | T_corrigida (silica): ");
   Serial.print(tempCorrigida, 1);
   Serial.println(" °C");
   delay(1000);
 }
}