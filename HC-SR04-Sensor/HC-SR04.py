import lgpio as GPIO
import time

# GPIO pin numbers (BCM numbering)
TRIG = 23
ECHO = 24

# Open GPIO chip (usually 0 on Raspberry Pi)
h = GPIO.gpiochip_open(0)

# Set TRIG as output and ECHO as input
GPIO.gpio_claim_output(h, TRIG)
GPIO.gpio_claim_input(h, ECHO)

def get_distance():
    # Ensure TRIG is LOW
    GPIO.gpio_write(h, TRIG, 0)
    time.sleep(0.05)

    # Send trigger pulse
    GPIO.gpio_write(h, TRIG, 1)
    time.sleep(0.00001)
    GPIO.gpio_write(h, TRIG, 0)

    # Timeout values (seconds)
    timeout_start = time.time()

    # Wait for ECHO to go HIGH
    while GPIO.gpio_read(h, ECHO) == 0:
        if time.time() - timeout_start > 0.03:
            print("ERROR: ECHO never went HIGH")
            return None
        pulse_start = time.time()

    # Wait for ECHO to go LOW
    timeout_start = time.time()
    while GPIO.gpio_read(h, ECHO) == 1:
        if time.time() - timeout_start > 0.03:
            print("ERROR: ECHO never went LOW")
            return None
        pulse_end = time.time()

    # Calculate distance
    pulse_duration = pulse_end - pulse_start
    distance = pulse_duration * 17150

    return round(distance, 2)






if __name__ == '__main__':
    try:
        while True:
            dist = get_distance()
            if dist is None:
                print("Sensor not responding (check wiring / voltage divider)")
            else:
                print("Measured Distance = {:.2f} cm".format(dist))
            time.sleep(1)

    except KeyboardInterrupt:
        print("Measurement stopped by user")

    finally:
        # Release GPIO resources
        GPIO.gpiochip_close(h)
