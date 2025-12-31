#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 5
#define BUZZER_PIN 6

MFRC522 rfid(SS_PIN, RST_PIN);

// Allowed UIDs
byte allowedCard[4] = {0x63, 0xE8, 0x6D, 0x28};
byte allowedKey[4]  = {0x23, 0x84, 0x09, 0x14};

bool checkUID(byte *uid, byte *allowed) {
  for (byte i = 0; i < 4; i++) {
    if (uid[i] != allowed[i]) return false;
  }
  return true;
}

void beep(int durationMs) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(durationMs);
  digitalWrite(BUZZER_PIN, LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  SPI.begin();
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  rfid.PCD_Init();

  Serial.println("RFID + Buzzer Access Control Ready");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  bool access =
    checkUID(rfid.uid.uidByte, allowedCard) ||
    checkUID(rfid.uid.uidByte, allowedKey);

  if (access) {
    Serial.println("Access Granted");
    beep(150);              // short beep
  } else {
    Serial.println("Access Denied");
    beep(600);              // long beep
  }

  delay(1000);              // prevent rapid re-trigger
  rfid.PICC_HaltA();
}
