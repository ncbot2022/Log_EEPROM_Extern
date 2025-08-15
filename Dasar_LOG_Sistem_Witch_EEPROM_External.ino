#include <Wire.h>

#define EEPROM_ADDR 0x57   
#define RECORD_SIZE 28    
#define MAX_RECORDS 49     
#define COUNTER_ADDR 1400  
byte coun_adrees = 0;

void eepromWriteRecord(uint8_t index, String data) {
  uint16_t eeAddress = index * RECORD_SIZE;
  while (data.length() < RECORD_SIZE) {
    data += " ";
  }
  if (data.length() > RECORD_SIZE) {
    data = data.substring(0, RECORD_SIZE);
  }
  for (uint8_t i = 0; i < RECORD_SIZE; i++) {
    Wire.beginTransmission(EEPROM_ADDR);
    Wire.write((int)(eeAddress >> 8));
    Wire.write((int)(eeAddress & 0xFF));
    Wire.write(data[i]);
    Wire.endTransmission();
    eeAddress++;
    delay(5);
  }
}

String eepromReadRecord(uint8_t index) {
  uint16_t eeAddress = index * RECORD_SIZE;
  String result = "";
  for (uint8_t i = 0; i < RECORD_SIZE; i++) {
    Wire.beginTransmission(EEPROM_ADDR);
    Wire.write((int)(eeAddress >> 8));
    Wire.write((int)(eeAddress & 0xFF));
    Wire.endTransmission();
    Wire.requestFrom(EEPROM_ADDR, 1);
    if (Wire.available()) {
      result += char(Wire.read());
    }
    eeAddress++;
  }
  return result;
}

byte readCounter() {
  Wire.beginTransmission(EEPROM_ADDR);
  Wire.write((int)(COUNTER_ADDR >> 8));    // high byte alamat
  Wire.write((int)(COUNTER_ADDR & 0xFF));  // low byte alamat
  Wire.endTransmission();
  Wire.requestFrom(EEPROM_ADDR, 1);
  if (Wire.available()) {
    return Wire.read();
  }
  return 0;
}

void saveCounter(byte value) {
  Wire.beginTransmission(EEPROM_ADDR);
  Wire.write((int)(COUNTER_ADDR >> 8));    // high byte alamat
  Wire.write((int)(COUNTER_ADDR & 0xFF));  // low byte alamat
  Wire.write(value);                       // tulis 1 byte
  Wire.endTransmission();
  delay(5); 
}

void logSistem(byte jenisLog, String time) {
  coun_adrees = readCounter();
  Serial.println(coun_adrees);
  if (coun_adrees >= MAX_RECORDS) {
    coun_adrees = 0;
    saveCounter(coun_adrees);
    while(true){
      Serial.println("Error: Index melebihi batas maksimum record!");
      delay(1000);
    }
    
  }

  String logText;
  if (jenisLog == 1) {
    logText = "ALARM   (" + time + ")"; 
  } else if (jenisLog == 2) {
    logText = "TRIP    (" + time + ")";
  } else {
    logText = "FAULT   (" + time + ")";
  }
  eepromWriteRecord(coun_adrees, logText);
  saveCounter(coun_adrees + 1);
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  logSistem(2, "15/08/2025 09:02");
  logSistem(2, "15/08/2025 09:03");
  logSistem(2, "15/08/2025 09:04");
  logSistem(1, "15/08/2025 09:05");
  logSistem(1, "15/08/2025 09:06");
  logSistem(1, "15/08/2025 09:07");
  logSistem(3, "15/08/2025 09:08");
  logSistem(3, "15/08/2025 09:09");
  logSistem(3, "15/08/2025 09:10");
  logSistem(3, "15/08/2025 09:11");

  for(int i= 0; i<=readCounter(); i++){
    Serial.println("Record " + String(i) + eepromReadRecord(i));
    delay(100);
  }
}

void loop() {

}
