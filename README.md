# MeltyBrain

1lb translational drift (meltybrain) combat robot firmware.

## Hardware
- Arduino Micro (ATmega32U4)
- Adafruit H3LIS331 high-g accelerometer (I2C: SDA=pin 2, SCL=pin 3)
- Repeat Robotics AM32 dual brushless drive ESC (signal A=pin 9, B=pin 10)
- Emax ECO II 2004 2000KV drive motors
- RadioMaster Pocket (ELRS) + ELRS receiver (CRSF on Serial1, pin 0)
- 3S 550mAh LiPo, Fingertech switch

## Status
- [x] Phase 2: accelerometer bench test (offsets X≈0.15g, Y≈0.45g, Z≈1.4g)
- [ ] Phase 3: ESC + motor bench test
- [ ] Phase 1: receiver (waiting on radio)
- [ ] Tank drive mode
- [ ] Melty mode
