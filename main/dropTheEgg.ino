void dropTheEgg(){
// Rotate the servo from 0 to 90 degrees
    for (int angle = 0; angle <= 90; angle++) {
        int pulseWidth = map(angle, 0, 90, minPulseWidth, maxPulseWidth);
        myServo.writeMicroseconds(pulseWidth);
        delay(15);
    }
    for (int angle = 90; angle >= 0; angle--) {
        int pulseWidth = map(angle, 90, 0, minPulseWidth, maxPulseWidth);
        myServo.writeMicroseconds(pulseWidth);
        delay(15);
    }
}