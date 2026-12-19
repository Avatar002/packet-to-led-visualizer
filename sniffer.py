from scapy.all import sniff, TCP, UDP, DNS
import socket
import time

ARDUINO_IP = "192.168.1.177" 
UDP_PORT = 8888
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

packet_count = 0
last_time = time.time()

def packet_parser(packet):
    global packet_count, last_time
    packet_count += 1
    current_time = time.time()
    
    try:
        if packet.haslayer(DNS):
            sock.sendto(b'D', (ARDUINO_IP, UDP_PORT))
        elif packet.haslayer(TCP) and (packet[TCP].dport in [80, 443]):
            sock.sendto(b'H', (ARDUINO_IP, UDP_PORT))
            
        if current_time - last_time >= 1.0:
            pps = packet_count
            packet_count = 0
            last_time = current_time
            
            if pps == 0: lv = 0
            elif pps < 50: lv = 1
            elif pps < 150: lv = 2
            elif pps < 300: lv = 3
            elif pps < 500: lv = 4
            else: lv = 5
            
            msg = f"S{lv}:{pps}".encode()
            sock.sendto(msg, (ARDUINO_IP, UDP_PORT))
            print(f"Log: {pps} PPS Sent.")
            
    except:
        pass

print("Full Dashboard System Running...")
sniff(prn=packet_parser, store=0)