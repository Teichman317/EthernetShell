import socket
import struct
import time

# 🎯 Packet fields
packet_id    = 0x02
packet_key   = 0xAA
reserved_1   = 0x00
reserved_2   = 0x00

# 🧱 Packed into 4-byte structure
packet = struct.pack('!BBBB', packet_id, packet_key, reserved_1, reserved_2)

# 📡 Destination
DEST_IP   = "192.168.1.179"  # Replace with your STM32 board IP
DEST_PORT = 5005

# 🌐 Bind to your Ethernet NIC
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind(('192.168.1.219', 0))  # Replace with your source IP if needed

# 🎛️ Loop at 30Hz
interval = 1.0 / 1.0  # ≈33.33 ms slowed it to one second

try:
    while True:
        sock.sendto(packet, (DEST_IP, DEST_PORT))
        print(f"Sent at {time.time():.3f}: {packet.hex()}")
        time.sleep(interval)
except KeyboardInterrupt:
    print("Stopped by user.")
finally:
    sock.close()
