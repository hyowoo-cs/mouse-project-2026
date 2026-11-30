# Hardware Components

## Main Components

| Component | Purpose | Notes |
|-----------|---------|-------|
| Temperature Sensor | Measure hand temperature | DS18B20 or similar |
| Heart Rate Sensor | Monitor user's heart rate | MAX30100 or pulse sensor |
| Peltier Element | Heating/Cooling | Uses Seebeck effect |
| Fan | Air circulation and Peltier cooling | |
| Arduino | Hardware control | Uno or compatible |
| Raspberry Pi | Web server and communication | Pi 3/4 recommended |

## Pin Connections (Arduino)

- Temperature Sensor: Digital Pin 2 (OneWire)
- Heart Rate Sensor: Analog Pin A0
- Peltier Heat: Digital Pin 3
- Peltier Cool: Digital Pin 4
- Fan: Digital Pin 5

## Notes

- Peltier element requires proper heat sink and power management
- Heart rate sensor needs proper filtering for accurate readings
- Serial communication between Arduino and Raspberry Pi at 9600 baud
