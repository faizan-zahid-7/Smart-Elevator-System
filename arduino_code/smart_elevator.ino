#include <Wire.h> 
#include <Keypad.h> 
#include "SevSeg.h" 
#include <Ultrasonic.h> 
#include <SoftwareSerial.h> 
#include "VoiceRecognitionV3.h" 
#include <Servo.h> 
Servo myservo;  // create servo object to control a servo 
VR myVR(11,12);    // 2:RX 3:TX, you can choose your favourite pins. 
uint8_t records[7]; // save record 
uint8_tbuf[64]; 
/* 
* Pass as a parameter the trigger and echo pin, respectively, 
* or only the signal pin (for sensors 3 pins), like: 
* Ultrasonic ultrasonic(13); 
*/ 
Ultrasonic ultrasonic(9, 10); 
Ultrasonic ultrasonic2(46, 47); 
int distance; 
int distance2; 
#define onee (1) 
#define twoo (2) 
#define threee (3) 
#define fourr (4) 
#define fivee (5) 
#define sixx (6) 
voidprintSignature(uint8_t *buf, intlen) 
{  
  inti; 
  for (i = 0; i<len; i++) { 
    if (buf[i] > 0x19 &&buf[i] < 0x7F) { 
      Serial.write(buf[i]); 
    } 
    else { 
      Serial.print("["); 
      Serial.print(buf[i], HEX); 
      Serial.print("]"); 
    } 
  } 
} 
voidprintVR(uint8_t *buf) 
{ 
  Serial.println("VR Index\tGroup\tRecordNum\tSignature"); 
  Serial.print(buf[2], DEC); 
  Serial.print("\t\t"); 
  if (buf[0] == 0xFF) { 
    Serial.print("NONE"); 
  } 
  else if (buf[0] & 0x80) { 
    Serial.print("UG "); 
    Serial.print(buf[0] & (~0x80), DEC); 
  } 
  else { 
    Serial.print("SG "); 
    Serial.print(buf[0], DEC); 
  } 
  Serial.print("\t"); 
  Serial.print(buf[1], DEC); 
  Serial.print("\t\t"); 
  if (buf[3] > 0) { 
    printSignature(buf + 4, buf[3]); 
  } 
  else { 
    Serial.print("NONE"); 
  } 
  Serial.println("\r\n"); 
} 
 
 
 
SevSegsevseg; 
char keys[4][4]={ 
 {'1','2','3','A'}, 
 {'4','5','6','B'}, 
 {'7','8','9','C'}, 
 {'*','0','#','D'}}; 
bytecolPin[4]={38,39,40,41}; 
byterowPin[4]={42,43,44,45}; 
Keypad keypad=Keypad(makeKeymap(keys),rowPin,colPin,4,4); 
                                      
#define forward 50 
#define reverse 51 
#define buzzer 36 
constint weight = A10; 
constint f1 = A0; 
constint f2 = A1; 
constint f3 = A2; 
constint f4 = A3; 
constint f5 = A7; 
constint f6 = A9; 
constint face = A5; 
constint mobile = 48;                                                                                                                   
constintvoiceModule = 49; 
intespData; 
intweightLimit; 
void setup() { 
 Serial.begin(115200); 
  myVR.begin(9600); 
 delay(2000); 
     //Set to 1 for single-digit display 
      bytenumDigits = 1; 
      //defines common pins while using multi-digit display. Left for single digit display 
      bytedigitPins[] = {}; 
      //Defines Arduino pin connections in order: A, B, C, D, E, F, G, DP 
      bytesegmentPins[] = {2,3,4,5,6,7,8}; 
      bytedisplayType = COMMON_CATHODE; //Use COMMON_ANODE for Common Anode display 
      boolresistorsOnSegments = true; //‘false’ if resistors are connected to common pin 
      //Initialize sevseg object. Use COMMON_ANODE instead of COMMON_CATHODE for CA display 
      sevseg.begin(displayType, numDigits, digitPins, segmentPins, resistorsOnSegments); 
      sevseg.setBrightness(90); 
 
 
 
 
 
      if (myVR.clear() == 0) { 
    Serial.println("Recognizer cleared."); 
  } else { 
    Serial.println("Not find VoiceRecognitionModule."); 
    Serial.println("Please check connection and restart Arduino."); 
    while (1); 
  } 
 if(myVR.load((uint8_t)onee) >= 0){ 
    Serial.println("1 loaded"); 
  } 
  if(myVR.load((uint8_t)twoo) >= 0){ 
    Serial.println("2 loaded"); 
  }if(myVR.load((uint8_t)threee) >= 0){ 
    Serial.println("3 loaded"); 
  } 
  if(myVR.load((uint8_t)fourr) >= 0){ 
    Serial.println("4 loaded"); 
  } 
  if(myVR.load((uint8_t)fivee) >= 0){ 
    Serial.println("5 loaded"); 
  } 
  if(myVR.load((uint8_t)sixx) >= 0){ 
    Serial.println("6 loaded"); 
  } 
   myservo.attach(52);  // attaches the servo on pin 52 to the servo object 
  pinMode(weight, INPUT); 
// pinMode(esp, INPUT); 
 pinMode(forward, OUTPUT); 
 pinMode(reverse, OUTPUT); 
 pinMode(buzzer, OUTPUT); 
 pinMode(mobile, INPUT); 
 pinMode(voiceModule, INPUT); 
} 
void loop() { 
int a = digitalRead(mobile); 
int b = digitalRead(voiceModule); 
// weightLimit = digitalRead(weight); 
  char key = keypad.getKey(); 
Serial.println("main"); 
 
 
 
//Serial.println(key); 
 sevseg.refreshDisplay(); 
   sevseg.setNumber(0);  
if (a == HIGH){ 
  for(;;){ 
    intoneFloor = analogRead(f1); 
    inttwoFloor = analogRead(f2); 
    intthreeFloor = analogRead(f3); 
    intfourFloor = analogRead(f4); 
    intfiveFloor = analogRead(f5); 
    intsixFloor = analogRead(f6); 
     intfaceData = analogRead(face); 
   Serial.print(oneFloor); 
   Serial.print("      "); 
   Serial.print(twoFloor); 
Serial.print("       "); 
   Serial.print(threeFloor); 
   Serial.print("      "); 
   Serial.print(fourFloor); 
   Serial.print("       "); 
   Serial.print(fiveFloor); 
   Serial.print("      "); 
   Serial.print(sixFloor); 
  Serial.println(); 
   if(oneFloor> 600){ 
  Serial.println("1"); 
       one(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(1);  
   }else if (twoFloor> 600){ 
 Serial.println("2"); 
       two(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(2);  
   } 
   else if (threeFloor> 600){ 
     Serial.println("3"); 
       three(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(3);  
 
 
 
 
 
   } 
   else if (fourFloor> 520){ 
     Serial.println("4"); 
       four(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(4);  
   } 
   else if (fiveFloor> 600){ 
     Serial.println("5"); 
  if(faceData> 600){ 
five(); 
   sevseg.refreshDisplay(); 
          sevseg.setNumber(5);  
          break;  
  }else{ 
    digitalWrite(buzzer, HIGH); 
    delay(2000); 
    digitalWrite(buzzer, LOW); 
    break; 
   }} 
   else if (sixFloor> 600){ 
      if(faceData> 600){ 
six();  
      sevseg.refreshDisplay(); 
          sevseg.setNumber(6);   
   break;  
  }else{ 
    digitalWrite(buzzer, HIGH); 
    delay(2000); 
    digitalWrite(buzzer, LOW); 
    break; 
  } 
   }else{ 
     Serial.println("A"); 
   } 
  Serial.println("A"); 
      int a = digitalRead(mobile); 
int b = digitalRead(voiceModule); 
 sevseg.refreshDisplay(); 
 
 
 
      if (a == LOW || b == HIGH){ 
        break; 
      }delay(500);} 
  } 
  else if (b == HIGH){ 
    for(;;){ 
  intfaceData = analogRead(face); 
 int ret; 
  ret = myVR.recognize(buf, 50); 
  if (ret > 0) { 
     switch(buf[1]){ 
  caseonee: 
         Serial.println("1"); 
       one(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(1);  
        break; 
      casetwoo: 
   Serial.println("2"); 
       two(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(2);  
        break; 
      casethreee: 
     Serial.println("3"); 
       three(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(3);  
        break;  
      casefourr: 
     Serial.println("4"); 
       four(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(4);  
        break; 
     casefivee: 
    Serial.println("5"); 
  if(faceData> 600){ 
five(); 
   sevseg.refreshDisplay(); 
 
 
 
 
 
          sevseg.setNumber(5);  
          break;  
  }else{ 
    digitalWrite(buzzer, HIGH); 
    delay(2000); 
    digitalWrite(buzzer, LOW); 
    break; 
  } 
          casesixx: 
    if(faceData> 600){ 
six();  
      sevseg.refreshDisplay(); 
          sevseg.setNumber(6);   
   break;  
  }else{ 
    digitalWrite(buzzer, HIGH); 
    delay(2000); 
    digitalWrite(buzzer, LOW); 
    break; 
  } 
        } 
        printVR(buf);  
  } 
Serial.println("B"); 
 sevseg.refreshDisplay(); 
    int a = digitalRead(mobile); 
int b = digitalRead(voiceModule); 
 sevseg.refreshDisplay(); 
      if (a == HIGH || b == LOW){ 
        break; 
      } 
    } 
  } 
  else { 
    for (;;){ 
       weightLimit = analogRead(weight); 
        if(weightLimit> 900){ 
          digitalWrite(buzzer , HIGH); 
          Serial.println(weightLimit);  
 
 
 
     Serial.println("Weight"); 
   }else if(weightLimit< 899){ 
      Serial.println(weightLimit);  
     digitalWrite(buzzer , LOW); 
      sevseg.refreshDisplay(); 
  char key = keypad.getKey(); 
 intfaceData = analogRead(face); 
 distance = ultrasonic.read(); 
 distance2 = ultrasonic2.read(); 
  Serial.print("1:    "); 
  Serial.print(distance); 
  Serial.print("      2:    "); 
  Serial.print(distance2); 
   Serial.print("    Face       "); 
  Serial.print(faceData); 
  Serial.println(""); 
switch (key) 
  { 
    //****************** 
    case '1': 
       Serial.println("1"); 
       one(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(1);  
      break; 
    case '2':  
       Serial.println("2"); 
       two(); 
       sevseg.refreshDisplay(); 
       sevseg.setNumber(2);   
      break; 
    case '3': 
    Serial.println("3"); 
three(); 
         sevseg.refreshDisplay(); 
          sevseg.setNumber(3);   
      break; 
    case '4':  
    Serial.println("4"); 
four();     
 
 
 
 
 
     sevseg.refreshDisplay(); 
          sevseg.setNumber(4);   
      break; 
  case '5':  
  Serial.println("5"); 
  if(faceData> 600){ 
five(); 
   sevseg.refreshDisplay(); 
          sevseg.setNumber(5);  
          break;  
  }else{ 
    digitalWrite(buzzer, HIGH); 
    delay(2000); 
    digitalWrite(buzzer, LOW); 
    break; 
  } 
   //   break; 
    //****************** 
    case '6':  
    Serial.println("6"); 
     if(faceData> 600){ 
six();  
      sevseg.refreshDisplay(); 
          sevseg.setNumber(6);   
   break;  
  }else{ 
    digitalWrite(buzzer, HIGH); 
    delay(2000); 
    digitalWrite(buzzer, LOW); 
    break; 
  } 
    //  break; 
} 
delay(900); 
 
       int a = digitalRead(mobile); 
int b = digitalRead(voiceModule); 
Serial.println("C"); 
 sevseg.refreshDisplay(); 
 
 
 
      if (a == HIGH || b == HIGH){ 
        break; 
      } 
    } 
  } 
  delay(500); 
} 
} 
void one(){ 
     if (distance < 94){ 
 myservo.write(35);  
for (;;) {  
      digitalWrite(reverse, HIGH); 
 distance = ultrasonic.read(); 
  distance2 = ultrasonic2.read(); 
        if (distance == 97 || distance2 == 3){ 
          digitalWrite(reverse, LOW); 
 myservo.write(120);  
 break; 
        }        
   }}}  
void two() { 
  distance = ultrasonic.read(); // Define and initialize distance 
  if (distance < 76) { 
    myservo.write(35);  
     for (;;) {  
   distance = ultrasonic.read(); 
   Serial.println(distance); 
   delay(300); 
     if (distance == 80 || distance == 81) { 
        digitalWrite(reverse, LOW); 
         myservo.write(120);  
        break; 
      }else{digitalWrite(reverse, HIGH); 
       digitalWrite(forward, LOW);} 
    } 
     } 
   else if (distance > 78) { 
     myservo.write(35);  
       for (;;) {  
 
 
   distance = ultrasonic.read(); 
   Serial.println(distance); 
   delay(300); 
     if (distance == 80 || distance == 81) { 
        digitalWrite(forward, LOW); 
         myservo.write(120);  
        break; 
      }else{digitalWrite(forward, HIGH); 
       digitalWrite(reverse, LOW);} 
    } 
     } 
  } 
void three(){ 
      distance2 = ultrasonic2.read(); 
delay(300); 
    if (distance2 > 31){ 
      myservo.write(35);  
  for (;;) {  
        distance2 = ultrasonic2.read(); 
     Serial.print(distance2); 
   Serial.print("     mode     "); 
   Serial.print("2"); 
   Serial.println(""); 
   delay(300); 
      if (distance2 == 33 || distance2 == 34) { 
        digitalWrite(reverse, LOW); 
  myservo.write(120);  
        break; 
      }else{   
        digitalWrite(reverse, HIGH);}    
    } 
   } else if (distance2 < 31){ 
     myservo.write(35);  
    for (;;) {  
   distance2 = ultrasonic2.read(); 
   Serial.print(distance2); 
   Serial.print("     mode     "); 
   Serial.print("1"); 
   Serial.println(""); 
 
   delay(300); 
      if (distance2 == 33 || distance2 == 34) { 
        digitalWrite(forward, LOW); 
           myservo.write(120);  
  
        break; 
      }else{   
       digitalWrite(forward, HIGH);} 
    } 
    }   
  } 
void four(){ 
   distance2 = ultrasonic2.read(); 
   delay(300); 
     if (distance2 < 47){ 
       myservo.write(35);  
   for (;;) {  
 
   distance2 = ultrasonic2.read(); 
   Serial.println(distance2); 
   delay(300); 
      if (distance2 == 48 || distance2 == 46) { 
        digitalWrite(forward, LOW); 
         myservo.write(120);  
  
        break; 
      }else{   
        digitalWrite(forward, HIGH);} 
     
         
    }  }else if (distance2 > 47){ 
      myservo.write(35);  
   for (;;) {  
        distance2 = ultrasonic2.read(); 
      if (distance2 == 48 || distance2 == 46) { 
          digitalWrite(reverse, LOW); 
         myservo.write(120);  
        break; 
      }else{digitalWrite(reverse, HIGH); 
      } 
 
     Serial.println(distance2); 
   delay(300); 
    } 
    } 
  } 
void five(){ 
     if (distance < 32){ 
       myservo.write(35);  
  for (;;) {  
   distance = ultrasonic.read(); 
   Serial.println(distance); 
   delay(300); 
      if (distance == 35 || distance == 36) { 
        digitalWrite(reverse, LOW); 
          myservo.write(120);  
        break; 
      }else{digitalWrite(reverse, HIGH); 
       digitalWrite(forward, LOW);} 
    }   
    }  else if (distance > 34){ 
      myservo.write(35);  
   for (;;) {  
        distance = ultrasonic.read(); 
      if (distance == 35 || distance == 36) { 
        digitalWrite(forward, LOW); 
           myservo.write(120);  
        break; 
      }else{  digitalWrite(reverse, LOW); 
        digitalWrite(forward, HIGH);}     
     Serial.println(distance); 
   delay(300); 
    } 
    } 
    }   
void six(){ 
     if (distance < 14){ 
      digitalWrite(forward, LOW); 
      } 
      else if (distance > 11){ 
 
 
 
        myservo.write(35);  
    for (;;) {  
        distance = ultrasonic.read(); 
      if (distance == 20 || distance == 19) { 
        digitalWrite(forward, LOW);     
  myservo.write(120);  
        break; 
      }else{  digitalWrite(reverse, LOW); 
        digitalWrite(forward, HIGH);} 
     Serial.println(distance); 
   delay(300); 
    } 
}} 
