#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R1, U8X8_PIN_NONE, 22, 21);

         char buffer[99];

    const int speedOutPin = 18;
    const int rpmOutPin = 19;


    const int speedPin = 14;
          int speedValue = 0;
          int speedLastValue = 0;

    const int speedMin = 0;
    const int speedMax = 142;


    long long rpmValue = 0;
    long long rpmLastValue = 0;

    const int rpmMin = 800;
    const int rpmMax = 12000;


    const int clutchPin = 32;
          int clutchState = 0;
          int clutchLastState = 0;


    const int gearUpPin = 35;
          int gearUpState = 0;
          int gearUpLastState = 0;


    const int gearDownPin = 34;
          int gearDownState = 0;
          int gearDownLastState = 0;


          int gearCurrent = 0;

    const int firstGearRatio = 2833;
    const int secondGearRatio = 1875;
    const int thirdGearRatio = 1412;
    const int fourthGearRatio = 1143;
    const int fifthtGearRatio = 957;
    const int sixthGearRatio = 818;

    const int primaryReductionRatio = 3227;
    const int secondaryReductionRatio = 3563;


    const int rearRimSize = 18;
    const int rearTireCoefficient = 14; // - 1.4 - * 18" * 2.54 (cm) = 64 cm


unsigned long logTime = 0;

    const int speakerPin = 3;
          int speakerPitch = 0;

const uint8_t *fontGear = u8g2_font_pressstart2p_8f;

void setup()
{
  delay(100);
  Serial.begin(115200);
  while (!Serial && millis() < 5000){}

  pinMode(speedPin, INPUT);

  pinMode(clutchPin, INPUT);
  pinMode(gearUpPin, INPUT);
  pinMode(gearDownPin, INPUT);

  pinMode(speedOutPin, OUTPUT);
  pinMode(rpmOutPin, OUTPUT);

  ledcAttach(speedOutPin, 1000, 12);
  ledcAttach(rpmOutPin, 10000, 10);

  logTime = millis();

  u8g2.begin();
  u8g2.setContrast(255); // set contrast to maximum 
  u8g2.setBusClock(400000); //400kHz I2C 
}

void loop()
{  
  gearUpState = digitalRead(gearUpPin);
  if ( gearUpState == 0 && gearUpLastState == 1 ) gearUpLastState = gearUpState;
  if ( gearUpState == 1 && gearUpLastState == 1 ) gearUpState = 0;
  if ( gearUpState == 1 && gearUpLastState == 0 ) gearUpLastState = gearUpState;

  gearDownState = digitalRead(gearDownPin);
  if ( gearDownState == 0 && gearDownLastState == 1 ) gearDownLastState = gearDownState;
  if ( gearDownState == 1 && gearDownLastState == 1 ) gearDownState = 0;
  if ( gearDownState == 1 && gearDownLastState == 0 ) gearDownLastState = gearDownState;

  if ( gearUpState == 1 && gearCurrent < 6 )  gearCurrent = gearCurrent + 1;
  if ( gearDownState == 1 && gearCurrent > 0) gearCurrent = gearCurrent - 1;


  speedValue = map(analogRead(speedPin), 0, 4095, speedMin, speedMax);

  if ( gearCurrent == 1 ) rpmValue = ( (long long) speedValue * primaryReductionRatio * firstGearRatio  * secondaryReductionRatio ) / ( (long long) rearRimSize * rearTireCoefficient * 254 * 314 * 6);
  if ( gearCurrent == 2 ) rpmValue = ( (long long) speedValue * primaryReductionRatio * secondGearRatio * secondaryReductionRatio ) / ( (long long) rearRimSize * rearTireCoefficient * 254 * 314 * 6);
  if ( gearCurrent == 3 ) rpmValue = ( (long long) speedValue * primaryReductionRatio * thirdGearRatio  * secondaryReductionRatio ) / ( (long long) rearRimSize * rearTireCoefficient * 254 * 314 * 6);
  if ( gearCurrent == 4 ) rpmValue = ( (long long) speedValue * primaryReductionRatio * fourthGearRatio * secondaryReductionRatio ) / ( (long long) rearRimSize * rearTireCoefficient * 254 * 314 * 6);
  if ( gearCurrent == 5 ) rpmValue = ( (long long) speedValue * primaryReductionRatio * fifthtGearRatio * secondaryReductionRatio ) / ( (long long) rearRimSize * rearTireCoefficient * 254 * 314 * 6);
  if ( gearCurrent == 6 ) rpmValue = ( (long long) speedValue * primaryReductionRatio * sixthGearRatio  * secondaryReductionRatio ) / ( (long long) rearRimSize * rearTireCoefficient * 254 * 314 * 6);

/*
  if ( currentGear == 1 ) speedCurrent = ( (long long) rpmValue * rearRimSize * rearTireCoefficient  * 254 * 314 * 6 ) / ( (long long) primaryReductionRatio * firstGearRatio  * secondaryReductionRatio );
  if ( currentGear == 2 ) speedCurrent = ( (long long) rpmValue * rearRimSize * rearTireCoefficient  * 254 * 314 * 6 ) / ( (long long) primaryReductionRatio * secondGearRatio * secondaryReductionRatio );
  if ( currentGear == 3 ) speedCurrent = ( (long long) rpmValue * rearRimSize * rearTireCoefficient  * 254 * 314 * 6 ) / ( (long long) primaryReductionRatio * thirdGearRatio  * secondaryReductionRatio );
  if ( currentGear == 4 ) speedCurrent = ( (long long) rpmValue * rearRimSize * rearTireCoefficient  * 254 * 314 * 6 ) / ( (long long) primaryReductionRatio * fourthGearRatio * secondaryReductionRatio );
  if ( currentGear == 5 ) speedCurrent = ( (long long) rpmValue * rearRimSize * rearTireCoefficient  * 254 * 314 * 6 ) / ( (long long) primaryReductionRatio * fifthtGearRatio * secondaryReductionRatio );
  if ( currentGear == 6 ) speedCurrent = ( (long long) rpmValue * rearRimSize * rearTireCoefficient  * 254 * 314 * 6 ) / ( (long long) primaryReductionRatio * sixthGearRatio  * secondaryReductionRatio );
*/

  clutchState = digitalRead(clutchPin);

  if ( gearCurrent == 0 || clutchState == 1 || rpmValue < 800 ) rpmValue = 800;

  if ( speedValue == 0 )  ledcWriteTone(speedOutPin, 0);
  else if ( speedValue != speedLastValue )
  {
    speedLastValue = speedValue;
    ledcWriteTone(speedOutPin, map(speedValue, speedMin, speedMax, 0, 1000));
  }
  if ( rpmValue == 0 )  ledcWriteTone(rpmOutPin, 0);
  else if ( rpmValue != rpmLastValue )
  {
    rpmLastValue = rpmValue;
    ledcWriteTone(rpmOutPin, map(rpmValue, rpmMin, rpmMax, rpmMin, rpmMax));
  }

  u8g2.firstPage();
  do {
    //u8g2.drawFrame(0,0,64,128);
    u8g2.setFont(fontGear);

    u8g2.drawStr
    ( 0
    , 8
    , "KMH:");

    u8g2.drawStr
    ( 0
    , 18
    , "RPM:");

    u8g2.drawStr
    ( 0
    , 28
    , "Gear:");

    u8g2.drawStr
    ( 0
    , 38
    , "Clutch:");

    u8g2.drawStr
    ( 0
    , 48
    , "GearU:");

    u8g2.drawStr
    ( 0
    , 58
    , "GearD:");

    u8g2.drawStr
    ( u8g2.getDisplayWidth() - ( u8g2.getMaxCharWidth() * numDigits(speedValue) )
    , 8
    , String(speedValue).c_str());

    u8g2.drawStr
    ( u8g2.getDisplayWidth() - ( u8g2.getMaxCharWidth() * numDigits(rpmValue) )
    , 18
    , String(rpmValue).c_str());

    u8g2.drawStr
    ( u8g2.getDisplayWidth() - ( u8g2.getMaxCharWidth() * numDigits(gearCurrent) )
    , 28
    , String(gearCurrent).c_str());

    u8g2.drawStr
    ( u8g2.getDisplayWidth() - ( u8g2.getMaxCharWidth() * numDigits(clutchState) )
    , 38
    , String(clutchState).c_str());

    u8g2.drawStr
    ( u8g2.getDisplayWidth() - ( u8g2.getMaxCharWidth() * numDigits(gearUpLastState) )
    , 48
    , String(gearUpLastState).c_str());

    u8g2.drawStr
    ( u8g2.getDisplayWidth() - ( u8g2.getMaxCharWidth() * numDigits(gearDownLastState) )
    , 58
    , String(gearDownLastState).c_str());

  } while (u8g2.nextPage());


  if ( millis() - logTime > 1000 )
  {
    logTime = millis();
    Serial.print("\n\n\n");
    Serial.printf("%d - Speed\n", speedValue);
    Serial.printf("%ld - RPM\n", rpmValue);
    Serial.printf("%d - Gear\n", gearCurrent);
    Serial.printf("%d - Clutch\n", clutchState);
    Serial.printf("%d - Gear Up\n", gearUpLastState);
    Serial.printf("%d - Gear Down\n", gearDownLastState);
  }
}

int numDigits(int i) {
  char str[20];
  sprintf(str, "%d", abs(i));
  return(strlen(str));
}