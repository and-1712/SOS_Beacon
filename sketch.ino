int buttonPin=2;
int rawButtonState;
int lastRawButtonState=HIGH;
int stableButtonState=HIGH;
unsigned long previousTime=0;
unsigned long debounceinterval=50;
int ledPin=13;
int ledState=LOW;
unsigned long previousLedtime=0;
int currentMode=3;
int SOSmode=0;
unsigned long SOStime=0;
int lastMode=-1;
const int ledpattern[18]= {
  HIGH, LOW, HIGH, LOW, HIGH, LOW,
  HIGH, LOW, HIGH, LOW, HIGH, LOW,
  HIGH, LOW, HIGH, LOW, HIGH, LOW  
};
const unsigned int sosDurations[18] = {
  200, 200, 200, 200, 200, 600,
  600, 200, 600, 200, 600, 600, 
  200, 200, 200, 200, 200, 1400 
};
void setup() {
pinMode(buttonPin, INPUT_PULLUP);
pinMode(ledPin, OUTPUT);  // put your setup code here, to run once:
Serial.begin(9600);
}
void blinkLed(unsigned long ledInterval){
  if (millis()-previousLedtime>=ledInterval){
    previousLedtime=millis();
    ledState=!ledState;
    digitalWrite(ledPin,ledState);
  }
}
void sosMode(){
  unsigned long duration;
  ledState=ledpattern[SOSmode];
  duration=sosDurations[SOSmode];
  digitalWrite(ledPin,ledState);
  if(millis()-SOStime>=duration){
    SOStime=millis();
    SOSmode=(SOSmode+1)%18;
  }
  }
void buttondebounce(){
rawButtonState=digitalRead(buttonPin);
if (rawButtonState!=lastRawButtonState){
  previousTime=millis();
  lastRawButtonState=rawButtonState;}
if (millis()-previousTime>=debounceinterval){
  if (stableButtonState!=rawButtonState){
    stableButtonState=rawButtonState;
    if(stableButtonState==LOW){
      currentMode=(currentMode+1)%4;
      }
}}
}
void loop() {
buttondebounce();
if (currentMode!=lastMode){
  previousLedtime=millis();
  SOStime=millis();
  SOSmode=0;
  ledState=LOW;
  digitalWrite(ledPin,LOW);
  lastMode=currentMode;
}
if (currentMode==0){
  sosMode();

}
else if (currentMode==1){
  blinkLed(1000);

}
else if (currentMode==2){
  blinkLed(100);
}  
else if (currentMode==3){
  ledState=LOW;
  digitalWrite(ledPin,ledState);

}}
  // put your main code here, to run repeatedly:



