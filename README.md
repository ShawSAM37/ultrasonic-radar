# Ultrasonic Radar — Arduino + HC-SR04 + Live Polar Plot

A low-cost radar prototype: an SG90 servo sweeps an HC-SR04 ultrasonic sensor
across 180° at 1° resolution while an Arduino Uno streams `angle:distance`
readings over serial; a Python client renders a live polar radar plot and the
hardware gives multi-modal feedback (RGB LED zones + buzzer tones scaled
1000→250 Hz with distance).

Measured performance (from our paper): ±1 cm calibrated accuracy within a
60 cm range, ~2 scans/second refresh, 6 s per 180° sweep, 450 mA @ 5 V.

Built for the Microprocessors & Microcontrollers course (VIT, SEM4) by
**Chinmay Agarwal, Sameer Shaw, and Debashish Dash** — full write-up in
[`docs/ieee-paper.pdf`](docs/ieee-paper.pdf).

## How it works

```
SG90 servo sweep (0–180°, 1° steps)
   └── HC-SR04 ping at each step → distance (cm)
         └── Arduino: LED zone + buzzer tone + "angle:distance\n" @ 9600 baud
               └── viz/radar.py: rolling polar scatter plot (Matplotlib)
```

## Running the visualizer

```bash
pip install pyserial matplotlib numpy
python viz/radar.py --port COM17        # your Arduino's serial port
```

## Firmware

The original course sketch wasn't archived; [`firmware/radar_sweep.ino`](firmware/radar_sweep.ino)
is a faithful reconstruction from the paper's specification (sweep timing,
serial protocol, LED/buzzer thresholds) — **untested on hardware** and marked
as such. The serial protocol it implements is exactly what `viz/radar.py`
consumes.

## Hardware

| Component | Role |
|---|---|
| Arduino Uno R3 | control + serial |
| HC-SR04 | ultrasonic ranging (2–60 cm used) |
| SG90 servo | 180° sweep, 3D-printed sensor mount |
| RGB LED | distance-zone indicator |
| Piezo buzzer | proximity tone (1000–250 Hz) |

## License

Released under the [MIT License](LICENSE).
