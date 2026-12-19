#include<BleGamepad.h>
// Creating a gamepad object with its name, manufacturer and battery level. as from class gamepad in header file
BleGamepad gamepad("Jayant's gamepad","Jay",100);
 BleGamepadConfiguration config;
const int BUTTON_PINS[4]={13,14,27,23};
//define BUTTON_IDS to map physical buttons to the Bluetooth button identifiers provided by the library.
/*BUTTON_1, BUTTON_2, etc. are predefined Bluetooth button identifiers provided by the BleGamepad library.*/
const int BUTTON_IDS[4]={BUTTON_1,BUTTON_2,BUTTON_3,BUTTON_4};
// Pins for the joystick push switches.
const int switch_left = 25;
const int switch_right = 26;
unsigned long previousTime=0;
// variables which will store the joystick centre values during startup.
 int centerLX ;
 int centerLY ;
 int centerRX ;
 int centerRY ;

int readAverage(int pin)
{/* joystick readings can fluctuate slightly, so taking 100 readings and averaging them gives a more stable centre value.*/
  int sum = 0;
  for(int i = 0 ; i < 100 ; i++)
  {
    sum += analogRead(pin);
    delay(1);// Takes roughly 100 ms to collect readings for one axis
  }
  return sum/100 ;
}
void setup() {
  analogReadResolution(12);// set the ESP32 ADC to 12-bit resolution, giving readings from 0 to 4095.
  pinMode(switch_left,INPUT_PULLUP);
  pinMode(switch_right,INPUT_PULLUP);
/* Storing the centre position of all four joystick axes at startup.
assuming Joysticks are left untouched while these readings are taken. */
  centerLX = readAverage(34);
  centerLY = readAverage(35);
  centerRX = readAverage(32);
  centerRY = readAverage(33);
  for(int i = 0 ; i < 4 ; i++)
  {
    pinMode(BUTTON_PINS[i],INPUT_PULLUP);
  }
  Serial.begin(9600);

    config.setButtonCount(10);//Allows 10 buttons.
    config.setHatSwitchCount(0);//not using D-pad.
    config.setAutoReport(false);//We will decide when to send the gamepad report.
    config.setAxesMin(-32767);
    config.setAxesMax(32767);
    config.setWhichAxes(true,true,true,true,false,false,false,false);//x,y,z,rx axes only
    gamepad.begin(&config);
}
// skipped smoothing average as too much averaging might delay controller response
int shapeAxis(int x,int centre)
{/*using a deadzone around the centre so small joystick fluctuations don't cause unwanted movement. 
The output also changes with how far the joystick is moved from its centre.*/ 
    int mapped;
    // sticks read 0.50 at rest because i was sending 0-32767 instead of -32767 to 32767. 
    // fixed it so the centre is 0 now , with a small deadzone.
    centre = constrain(centre, 300, 3795); // Keep the calibrated centre within a reasonable ADC range.
    int diff = x-centre;//for callibration using difference between the current reading and the centre position and then use diff for decision.
    mapped =0 ;
   if (diff<-250)
        mapped = map(diff,-centre, -250, -32767, 0);//formula that helps for left intensity
    else if(diff>250)
        mapped = map(diff,250, 4095-centre, 0, 32767);//formula that helps for right intensity

    return constrain(mapped,-32767,32767);//constrain() before returning, to ensure the final value within the range accepted by the gamepad.

}
void loop() {
  if(gamepad.isConnected())
  {
  int x_axis1 = analogRead(34);
  int y_axis1 = analogRead(35);
  gamepad.setLeftThumb(shapeAxis(x_axis1,centerLX), shapeAxis(y_axis1,centerLY));
  int x_axis2 = analogRead(32);
  int y_axis2 = analogRead(33);
  gamepad.setZ(shapeAxis(x_axis2,centerRX));
  gamepad.setRX(shapeAxis(y_axis2,centerRY));
/*Not pressed = HIGH
Pressed = LOW*/
  for(int i = 0 ; i < 4 ; i++)
  {
    int state = digitalRead(BUTTON_PINS[i]);
    if(state == HIGH) gamepad.release(BUTTON_IDS[i]);
    else gamepad.press(BUTTON_IDS[i]);
  }
  //for joystick switch
  if(digitalRead(switch_left) == LOW) gamepad.press(BUTTON_9);
  else gamepad.release(BUTTON_9);
  if(digitalRead(switch_right) == LOW) gamepad.press(BUTTON_10);
  else gamepad.release(BUTTON_10);

  unsigned long currentTime = millis();
  if(currentTime-previousTime >= 10)
  {
    gamepad.sendReport();
    previousTime=currentTime;
  }
  }
}
