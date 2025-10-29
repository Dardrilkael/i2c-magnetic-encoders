#include <Wire.h>

TwoWire Wire2(1);

#define SCL 26
#define SDA 14

const byte MT6701_ADDR = 0x06;
const byte AS5600_ADDR = 0x36;

int readMT6701();
int readAS5600();

void setup()
{
  Serial.begin(115200);

  // Initialize wire 2
  Wire2.begin(SCL, SDA);
  Wire2.setClock(100000);
}

void loop()
{
  int mt_raw = readMT6701();
  if (mt_raw >= 0)
  {
    float deg = mt_raw * 360.0 / 16383.0; // 14-bit
    Serial.printf("MT6701: %f°\n", deg);
  }
  int as_raw = readAS5600();
  if (as_raw >= 0)
  {
    float deg = as_raw * 360.0 / 4095.0; // 12-bit
    Serial.printf("AS5600: %f°\n", deg);
  }
  Serial.println();
  delay(500);
}


int readMT6701() 
{
    Wire2.beginTransmission(MT6701_ADDR);
    Wire2.write(0x03);          
    Wire2.endTransmission(false);
    Wire2.requestFrom((int)MT6701_ADDR, 2);

    int angle_h = Wire2.read();
    int angle_l = Wire2.read();
    return (angle_h << 6) | angle_l; // 14-bit module scaling
}

int readAS5600()
{
  Wire2.beginTransmission(AS5600_ADDR);
  Wire2.write(0x0C); // ANGLE register high byte
  Wire2.endTransmission(false);
  Wire2.requestFrom(AS5600_ADDR, 2);
  int h = Wire2.read();
  int l = Wire2.read();
  return ((h << 8) | l) ; // 12-bit
}