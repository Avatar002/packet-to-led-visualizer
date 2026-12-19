# Packet-to-LED Visualizer

Shows live network activity on physical hardware. A Python script captures packets with Scapy, picks out DNS
and web traffic, and sends events and the packet rate over UDP to an Arduino that drives LEDs, a buzzer and an
I2C LCD.

- `sniffer.py`: runs on the PC (set `ARDUINO_IP` to your board's address)
- `led_visualizer/led_visualizer.ino`: Arduino sketch (Ethernet shield)

## Run
```bash
pip install scapy
python sniffer.py
```
Packet capture needs administrator rights (on Windows, install Npcap). Only capture on networks you are allowed to monitor.
