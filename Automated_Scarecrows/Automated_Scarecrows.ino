/*
Code Name:Automated Scarecrow
Author: RoboSiddhi

⚠ Warning

This project and its code are shared for learning and personal use only.  
Commercial use, redistribution, or selling (in any form) of this code or
project is not allowed without proper permission.  

                                                                                 .                 
              !^           .   ..   ..            
              ??^~~~^.      ....:....             
             :P5J?7?JY5.   ...^:::^..             
            .BG5JY75&JYG   ...^:::^..             
            .BBBP57?YYYG.   ....::::              
             :YBBGYJ??Y?   .  .^ YGGY.            
              :!BBBBY!:       .G??5BP^            
            ~GP5P5??77!7:    .^J55Y!              
           ^#57!7#5777!?57~:~77JG~                
           ?#G5PB#57777!B5GG5YPJ.                 
          .BGYY&&BPY???J!!Y5Y7:                   
          :7!~!7777!!!!^     
                               
Description: Automated Scarecrows is an robot which have an Ultrasonic sensor
 to detect birds and animals and provide a signal to the microcontroller to 
opperates the servo,buzzer and a scary light which provides protection to the
crops.  
Great for
learning robotics, DIY projects, and basic STEM applications.
*/
#include <Servo.h>

#define trigPin 3
#define echoPin 2
#define ledPin 4
#define buzzerPin 5  

Servo myservo;

void setup() {
    Serial.begin(9600);
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
    pinMode(ledPin, OUTPUT);
    pinMode(buzzerPin, OUTPUT);
  
myservo.attach(9);
myservo.write(0);
    Serial.println("Ultrasonic + Servo + LED + Buzzer Test Started...");
}

void loop() {
    long duration;
    int distance;

// Send ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

// Read echo
    duration = pulseIn(echoPin, HIGH);
    distance = duration * 0.034 / 2;  // convert to cm

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

// If object detected within 15 cm
if (distance > 0 && distance < 15) {
    Serial.println("⚡ Object Detected! Moving servo 5 times + LED & Buzzer...");

// Servo move 5 times
    for (int i = 0; i < 5; i++) {
    myservo.write(0);
    delay(300);
    myservo.write(90);
    delay(300);
    }

// LED + Buzzer blink/beep 3 times
    for (int i = 0; i < 3; i++) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    delay(300);
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    delay(300);
    }

    myservo.write(0);  // reset position
    Serial.println("✅ Action complete. Waiting for next detection...");
    delay(2000);       // small pause to avoid continuous triggering
} 
 else 
 {
    myservo.write(0);   // stay idle
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

    delay(200);
}
