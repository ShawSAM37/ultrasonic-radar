"""Live polar radar plot for the Arduino ultrasonic radar.

Reads "angle:distance" lines from serial and renders a rolling
Matplotlib polar scatter of the last 20 detections.
"""

import argparse

import numpy as np
import serial
from matplotlib import pyplot as plt


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--port", default="COM17", help="Arduino serial port (e.g. COM17, /dev/ttyACM0)")
    parser.add_argument("--baud", type=int, default=9600)
    parser.add_argument("--max-range", type=int, default=100, help="Plot range cap in cm")
    parser.add_argument("--trail", type=int, default=20, help="Number of recent points to keep on screen")
    args = parser.parse_args()

    ser = serial.Serial(args.port, args.baud, timeout=1)

    fig = plt.figure()
    ax = fig.add_subplot(111, projection="polar")
    ax.set_theta_zero_location("N")
    ax.set_theta_direction(-1)
    ax.set_ylim(0, args.max_range)
    ax.set_title("Radar Data", va="bottom")

    angles: list[float] = []
    distances: list[int] = []
    scatter = ax.scatter(angles, distances, c="r", marker="o")

    while True:
        data = ser.readline().decode(errors="ignore").strip()
        if not data or ":" not in data:
            continue

        angle_str, distance_str = data.split(":", 1)
        try:
            angle = int(angle_str) - 90
            distance = min(int(distance_str), args.max_range)
        except ValueError:
            continue

        print(f"Angle: {angle}, Distance: {distance}")
        angles.append(np.deg2rad(angle))
        distances.append(distance)
        if len(angles) > args.trail:
            angles.pop(0)
            distances.pop(0)

        scatter.set_offsets(np.c_[angles, distances])
        plt.pause(0.001)


if __name__ == "__main__":
    main()
