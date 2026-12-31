bool sulamaAktif = false;
bool arizaKilidi = false;
unsigned long baslangicZamani = 0;
unsigned long sonRaporZamani = 0;

void setup() {
  pinMode(8, OUTPUT);        // Pompa ışığı
  pinMode(9, OUTPUT);        // Sesli alarm (Buzzer)
  pinMode(10, OUTPUT);       // Arıza ışığı
  pinMode(2, INPUT_PULLUP);  // Depo boş düğmesi
  pinMode(4, INPUT_PULLUP);  // Sıfırlama (Reset) düğmesi
  Serial.begin(9600);
}

void loop() {
  int nem = analogRead(A0);
  bool depoBos = (digitalRead(2) == LOW);
  bool resetBasildi = (digitalRead(4) == LOW);

  if (arizaKilidi) {
    sulamaAktif = false;
    if (resetBasildi) {
      arizaKilidi = false;
      noTone(9);
    }
  } else if (depoBos) {
    sulamaAktif = false;
  } else if (!sulamaAktif && nem < 300) {
    sulamaAktif = true;
    baslangicZamani = millis();
  } else if (sulamaAktif && nem > 600) {
    sulamaAktif = false;
  }

  if (sulamaAktif && (millis() - baslangicZamani >= 10000)) {
    sulamaAktif = false;
    arizaKilidi = true;
    tone(9, 1000);
  }

  if (sulamaAktif) {
    digitalWrite(8, HIGH);
  } else {
    digitalWrite(8, LOW);
  }

  if (arizaKilidi) {
    digitalWrite(10, HIGH);
  } else {
    digitalWrite(10, LOW);
  }

  if (millis() - sonRaporZamani >= 1000) {
    sonRaporZamani = millis();
    Serial.print("Nem: ");
    Serial.print(nem);
    Serial.print(" | Durum: ");
    if (arizaKilidi) {
      Serial.println("ARIZA KILIDI");
    } else if (depoBos) {
      Serial.println("DEPO BOS");
    } else if (sulamaAktif) {
      Serial.println("SULAMA ACIK");
    } else {
      Serial.println("BEKLEME");
    }
  }
}
