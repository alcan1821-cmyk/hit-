const int gazPin = A0;     // MQ-2 analog cikis pini
const int buzzerPin = 8;   // Buzzer pini

int gazDegeri = 0;         // Okunan analog deger (0 - 1023)
int esikDegeri = 350;      // Ortama gore ayarlanacak uyari esigi

void acilisSesiCal() {
  // Yukari dogru kisa 3 notalik "sistem hazir" melodisi
  int notalar[] = {1000, 1400, 1900};
  int sureler[] = {110, 110, 180};

  for (int i = 0; i < 3; i++) {
    tone(buzzerPin, notalar[i]);
    delay(sureler[i]);
    noTone(buzzerPin);
    delay(50);
  }
}

void setup() {
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("MQ-2 Gaz Sensoru Isiniyor...");

  acilisSesiCal(); // Cihaz acildiginda calisir

  delay(5000); // Kisa baslangic beklemesi
  Serial.println("Sistem Hazir!");
}

void loop() {
  gazDegeri = analogRead(gazPin);

  Serial.print("Gaz Seviyesi: ");
  Serial.println(gazDegeri);

  if (gazDegeri >= esikDegeri + 200) {
    // Kritik tehlike: hizli ve kesintisiz alarm
    tone(buzzerPin, 2400);
    delay(120);
    noTone(buzzerPin);
    delay(60);
  } else if (gazDegeri >= esikDegeri) {
    // Erken uyari: orta hizda kesikli bip
    tone(buzzerPin, 1800);
    delay(200);
    noTone(buzzerPin);
    delay(350);
  } else {
    // Guvenli durum
    noTone(buzzerPin);
    delay(200);
  }
}