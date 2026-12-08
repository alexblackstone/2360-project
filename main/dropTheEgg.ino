void dropTheEgg(){
// Rotate the servo from 0 to 90 degrees
    for (int angle = 0; angle <= 180; angle++) {
        int pulseWidth = map(angle, 0, 180, minPulseWidth, maxPulseWidth);
        myServo.writeMicroseconds(pulseWidth);
        delay(15);
    }
    for (int angle = 180; angle >= 0; angle--) {
        int pulseWidth = map(angle, 180, 0, minPulseWidth, maxPulseWidth);
        myServo.writeMicroseconds(pulseWidth);
        delay(15);
    }
}