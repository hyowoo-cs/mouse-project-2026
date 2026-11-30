#!/usr/bin/env python3
"""
Smart Mouse - Raspberry Pi Web Server
Communicates with Arduino via Serial and serves data to Android app
"""

from flask import Flask, jsonify, request
import serial
import threading
import time
import json

app = Flask(__name__)

# Serial connection to Arduino
try:
    ser = serial.Serial('/dev/ttyUSB0', 9600, timeout=1)
except:
    ser = None
    print("Warning: Could not connect to Arduino. Running in simulation mode.")

# Shared data
data = {
    "temperature": 25.0,
    "heart_rate": 72,
    "heating": False,
    "cooling": False,
    "last_update": time.time()
}

def serial_reader():
    """Background thread to read data from Arduino"""
    global data
    while True:
        if ser and ser.in_waiting:
            try:
                line = ser.readline().decode('utf-8').strip()
                if line.startswith("TEMP:"):
                    parts = line.split(',')
                    data["temperature"] = float(parts[0].split(':')[1])
                    data["heart_rate"] = int(parts[1].split(':')[1])
                    data["heating"] = parts[2].split(':')[1] == "1"
                    data["cooling"] = parts[3].split(':')[1] == "1"
                    data["last_update"] = time.time()
            except Exception as e:
                print(f"Serial read error: {e}")
        time.sleep(0.1)

# Start serial reader thread
if ser:
    threading.Thread(target=serial_reader, daemon=True).start()

@app.route('/api/status', methods=['GET'])
def get_status():
    """Get current status"""
    return jsonify(data)

@app.route('/api/control', methods=['POST'])
def control():
    """Send control command to Arduino"""
    cmd = request.json.get('command', '')
    if ser and cmd in ['HEAT_ON', 'COOL_ON', 'OFF']:
        ser.write(f"{cmd}\n".encode())
        return jsonify({"status": "ok", "command": cmd})
    return jsonify({"status": "error", "message": "Invalid command or no Arduino"})

@app.route('/')
def index():
    return """
    <h1>Smart Mouse Server</h1>
    <p>API Endpoints:</p>
    <ul>
        <li>GET /api/status - Get current temperature and heart rate</li>
        <li>POST /api/control - Send command (HEAT_ON, COOL_ON, OFF)</li>
    </ul>
    """

if __name__ == '__main__':
    print("Smart Mouse Server starting on http://0.0.0.0:5000")
    app.run(host='0.0.0.0', port=5000, debug=False)
