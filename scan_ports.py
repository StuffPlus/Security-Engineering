import socket

# List of ports from your netstat output
ports = [
    30102, 10103, 33210, 30810, 2010, 30107, 31036, 3010, 31011, 
    8100, 8101, 8102, 8103, 8104, 8106, 31050, 24106, 8107, 8108, 
    8109, 31310, 24910, 21040, 10769, 30610, 21010, 26101
]

def check_port(port):
    try:
        s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        s.settimeout(1) # Short timeout
        s.connect(('127.0.0.1', port))
        
        # The server sends "Waiting for data stream...\n" immediately
        banner = s.recv(1024).decode('utf-8', errors='ignore')
        
        if "Waiting for data stream" in banner:
            print(f"[+] FOUND IT! Port {port} is the target.")
            return True
        else:
            print(f"[-] Port {port} is open but sent: {banner.strip()}")
            
        s.close()
    except Exception as e:
        # print(f"[-] Port {port} failed: {e}")
        pass
    return False

print("Scanning ports for challenge 10 banner...")
for port in ports:
    if check_port(port):
        break
print("Scan complete.")
