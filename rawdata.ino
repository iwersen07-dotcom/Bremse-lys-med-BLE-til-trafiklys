#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <Adafruit_NeoPixel.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLEAdvertising.h>

/* This driver reads raw data from the BNO055

   Connections
   ===========
   Connect SCL to analog 5
   Connect SDA to analog 4
   Connect VDD to 3.3V DC
   Connect GROUND to common ground

   History
   =======
   2015/MAR/03  - First release (KTOWN)
*/

/* Set the delay between fresh samples */
#define BNO055_SAMPLERATE_DELAY_MS (10)
#define PIN      5
#define N_LEDS 8

Adafruit_NeoPixel strip = Adafruit_NeoPixel(N_LEDS, PIN, NEO_GRB + NEO_KHZ800);

// Check I2C device address and correct line below (by default address is 0x29 or 0x28)
//                                   id, address
Adafruit_BNO055 bno = Adafruit_BNO055(-1, 0x29, &Wire);

/**************************************************************************/
/*
    Arduino setup function (automatically called at startup)
*/
/**************************************************************************/
void setup(void)
{
  Serial.begin(115200);

    strip.begin();
    brems(false);

    BLEDevice::init("CykelJakke_RANDOMID1"); // Navn som trafiklyset genkender

    BLEServer *pServer = BLEDevice::createServer();
    BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();

  pAdvertising->start(); // Start med at sende signal    



  //while (!Serial) delay(10);  // wait for serial port to open!

  Serial.println("Orientation Sensor Raw Data Test"); Serial.println("");

  /* Initialise the sensor */
  if(!bno.begin())
  {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
    while(1);
  }

  delay(1000);

  /* Display the current temperature */


  bno.setExtCrystalUse(true);

  Serial.println("Calibration status values: 0=uncalibrated, 3=fully calibrated");
}


/**************************************************************************/
/*
    Arduino loop function, called once 'setup' is complete (your own code
    should go here)
*/
/**************************************************************************/
int xSpeed,ySpeed,zSpeed;
float bremseGrænseværdi=-1.0;
bool bremser=false;
unsigned long bremsetid = 0;
unsigned long bremsetidMinimum=50;
unsigned long count=0;

void loop(void)
{
  // Possible vector values can be:
  // - VECTOR_ACCELEROMETER - m/s^2
  // - VECTOR_MAGNETOMETER  - uT
  // - VECTOR_GYROSCOPE     - rad/s
  // - VECTOR_EULER         - degrees
  // - VECTOR_LINEARACCEL   - m/s^2
  // - VECTOR_GRAVITY       - m/s^2
  imu::Vector<3> acc = bno.getVector(Adafruit_BNO055::VECTOR_LINEARACCEL);

  /* Display the floating point data */
  xSpeed+=acc.x();
  ySpeed+=acc.y();
  zSpeed+=acc.z();

  if(acc.y()<bremseGrænseværdi && bremser==false) {
    bremser = true;
    bremsetid=millis();
  }
  else if(acc.y()>bremseGrænseværdi) {
    bremser = false;
  }

  if(bremser) count++;
  else count=0;

  if(bremser && millis()-bremsetid>bremsetidMinimum) brems(true);//digitalWrite(ledpin,HIGH);
  //else digitalWrite(ledpin, LOW);
  else if(!bremser) brems(false);// digitalWrite(ledpin, LOW);

  
  Serial.print("min:-4.0");
  Serial.print("\tmax:4.0");
  Serial.print("\tBremser:");
  Serial.print(bremser);
    Serial.print("\tcount:");
  Serial.print(count);
  //Serial.print("\tX:");
  //Serial.print(acc.x());
  Serial.print("\tY:");
  Serial.print(acc.y());
  //Serial.print("\tZ:");
  //Serial.print(acc.z());
  //  Serial.print("\txSpeed:");
  //Serial.print(xSpeed);
  //  Serial.print("\tySpeed:");
  //Serial.print(ySpeed);

  //  Serial.print("\tzSpeed:");
  //Serial.print(zSpeed);

  Serial.println("");

  /* 
  // Quaternion data
  imu::Quaternion quat = bno.getQuat();
  Serial.print("qW: ");
  Serial.print(quat.w(), 4);
  Serial.print(" qX: ");
  Serial.print(quat.x(), 4);
  Serial.print(" qY: ");
  Serial.print(quat.y(), 4);
  Serial.print(" qZ: ");
  Serial.print(quat.z(), 4);
  Serial.print("\t\t");
  */

  /* Display calibration status for each sensor. */


  delay(BNO055_SAMPLERATE_DELAY_MS);
}

void brems(bool on){
    uint32_t farven=0;
  if (on) farven=strip.Color(255, 0, 0);
  
   for(int i=0;i<N_LEDS;i++)
  {
    strip.setPixelColor(i  , farven); // Draw new pixel
  }
  strip.show();
}
