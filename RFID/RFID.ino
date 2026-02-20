#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN D8
#define RST_PIN D3

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(9600);
  SPI.begin();              
  mfrc522.PCD_Init();       

  Serial.println();
  Serial.println("Scan your RFID card...");
}

void loop() {

  // Look for new card
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Select the card
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  Serial.println("========================");
  Serial.print("Card UID (HEX): ");

  // Print UID in HEX
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) {
      Serial.print("0");
    }
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    Serial.print(" ");
  }

  Serial.println();

  // Convert UID to Decimal
  unsigned long decimalID = 0;
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    decimalID = decimalID * 256 + mfrc522.uid.uidByte[i];
  }

  Serial.print("Card UID (DEC): ");
  Serial.println(decimalID);

  Serial.println("========================");

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();

  delay(1000);   // small delay to prevent multiple reads
}
