// Konstanten
int PinRot = 12;
int PinGruen = 11;
int ZeitLeucht = 500;  //In Millisekunden
int ZeitAus = 100;

//Test Kippschalter
const int PinLOW = A7;
const int PinHIGH = A5;
const int ArduinoLED = 13;

//Variablen
bool Fehler = false;

void setup() {
  pinMode(PinRot, OUTPUT);
  pinMode(PinGruen, OUTPUT);
  pinMode(PinLOW, INPUT);
  pinMode(PinHIGH, OUTPUT);
  pinMode(ArduinoLED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  
  if (Fehler == true)
  {
    Serial.println("Clean button press registered!");
    delay(1000);
    Fehler = false;
  }
  digitalWrite(ArduinoLED, HIGH);
  analogWrite(PinHIGH, HIGH);
  float reading = analogRead(PinLOW);
  if (reading == 0)
  {
    Fehler = true;
  }
  Serial.println(reading);
  //Serial.println(Fehler);
  delay(100);


}

void blink () {
  Fehler = true;
}
