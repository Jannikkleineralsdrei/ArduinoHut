// Konstanten
int PinRot = 12; //Fraglich Relevanz? 
int PinGruen = 11; //Dito
int ZeitLeucht = 500;  //In Millisekunden
int ZeitAus = 100;
int RandomBegrenzung = 500;
int delayRandom =50;
int PinLOW1 = A7; 
int PinLOW2 = A9; //Den hier überprüfen
int PinHIGH = A5;
int delayFehler=50;
int delayParty=100;
int PinRot1 = 12;
int PinGruen1 = 11;
int PinRot2 = 9;
int PinGruen2 = 7;


void setup() {
  pinMode(PinRot, OUTPUT);
  pinMode(PinGruen, OUTPUT);
  pinMode(PinLOW1, INPUT);
  pinMode(PinHIGH, OUTPUT);
  //Initialisierung von PinHIGH für mögliche Schalter Abfrage 
  analogWrite(PinHIGH, HIGH);
  Serial.begin(9600);
}

//Test und veraltete Funktionen /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void FehlerAlt(){
int randNummer=random(RandomBegrenzung);
for(int i=0;i<RandomBegrenzung;i++)

  if(i==randNummer)
  {
    digitalWrite(PinGruen,LOW);
    analogWrite(PinHIGH, HIGH);
    while (analogRead(PinLOW) != false)
    {
    Serial.println(PinLOW1);
    digitalWrite(PinRot,HIGH);
    delay(delayFehler);
    digitalWrite(PinRot,LOW);
    delay(delayFehler);
    }
    delay (500);
    Serial.println("Clean button press registered!");
    return;        
  }
  else delay(delayRandom);
 }

//Taster Test Funktion
// Hat zumindest von der Ausgabe her funktioniert, aber falsche Werte ausgegeben denke das Potential wird nicht vernünftig gehalten mit dme Mini Widerstand da 
 void TasterTest (){
  if (analogRead(PinLOW1) == 0) { //Erweitern theoretisch auf den 2 Pin für Testen könnte man mit übergeben machen oder einfach händischndern 
    Serial.println("Taster gedrueckt");
  } else {
    Serial.println("Taster nicht gedrueckt");
  }
  delay(500);
  }

// Blinken Funktion
// Zeiten können oben angepasst werden, müsste noch entsprechend verkabelt werden 
// TODO: sollte wahrscheinlich generalisiert werden, dass man das quasi in der FUnktion übergibt, was wie blinken soll 
  void Blinken(){
  analogWrite(PinHIGH, HIGH);
  digitalWrite(PinRot,HIGH);
  digitalWrite(PinGruen,HIGH);
  delay(ZeitLeucht);

  digitalWrite(PinRot,LOW);
  digitalWrite(PinGruen,LOW);
  delay(ZeitAus);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 
void Fehler(){
int randNummer=random(RandomBegrenzung);
for(int i=0;i<RandomBegrenzung;i++)
  if(i==randNummer)
  {
    digitalWrite(PinGruen,LOW);
    analogWrite(PinHIGH, HIGH);
    while (analogRead(PinLOW1) != false)
    {
    Serial.println(PinLOW1);
    digitalWrite(PinRot,HIGH);
    delay(delayFehler);
    digitalWrite(PinRot,LOW);
    delay(delayFehler);
    }
    delay (500);
    Serial.println("Clean button press registered!");
    return;        
  }
  else delay(delayRandom);
 }

//Party Funktion 
void Party(){
  int Lichte[4] = {PinRot1, PinGruen1, PinRot2, PinGruen2};
  int LichteGruen[2] ={PinGruen1, PinGruen2};
  int m = 0;

  while(analogRead(PinLOW2) != false) //Den hier habe ich auf Pin2 gändert um einheitlich zu halten wie aktiviert/deaktiviert wird
  {
    for(int i = 0; i < 4; i++)
    {
      if (i == 3)
      {
        m = 0;
      }
      else
      {
        m = i + 1;
      }
      digitalWrite(Lichte[i], LOW);
      delay(delayParty);
      digitalWrite(Lichte[m], HIGH);
      delay(delayParty);
    }  
  }
}


void loop(){
// Grünes Leuchten als Standardcase 
while ((analogRead(PinLOW1) != false) && (analogRead(PinLOW2) != false) )
{
  digitalWrite(PinGruen,HIGH);
  delay(ZeitLeucht);

  digitalWrite(PinGruen,LOW);
  delay(ZeitAus);
}
if (analogRead(PinLOW1) != false)
{
  Fehler();
}
if (analogRead(PinLOW2) != false)
{
  Party();
}
}