
import serial

PORT = "COM3"
BAUD_RATE = 38400
TIMEOUT = 1

try:
    ser = serial.Serial(PORT, baudrate=BAUD_RATE, timeout=TIMEOUT)
except serial.SerialException as e:
    print(f"Error opening serial port: {e}")
    raise SystemExit(1)

try:
    while True:
        data = ser.readline().decode('utf-8').rstrip()

        if data:
            print(data)

except KeyboardInterrupt:
    print("\nProgram stopped by user.")

finally:
    ser.close()
    print("Serial port closed.")
