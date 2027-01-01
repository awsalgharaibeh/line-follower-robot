# 🏁 Line Follower Robot

**3rd place, ELCOMHU Line Follower competition** · Team Spectrum 2, Al-Balqa Applied University

![ESP32](https://img.shields.io/badge/MCU-ESP32-blue) ![PID](https://img.shields.io/badge/Control-PID-green) ![Sensor](https://img.shields.io/badge/Sensor-TCRT5000_x5-orange)

<p align="center">
  <img src="images/lf-award.jpg" width="600" alt="Team Spectrum 2 receiving the 3rd place award, May 2025">
</p>

## Overview
A competition line follower built by a team covering programming, electrical and mechanical design.

<p align="center">
  <img src="images/lf-robots.jpg" width="600" alt="Spectrum team line follower robots at the competition">
</p>

## How it works
```mermaid
flowchart LR
  S[5-channel TCRT5000<br>IR array] --> E[ESP32<br>line position] --> P[PID controller] --> M[Motors]
  M -. robot moves .-> S
```

## Design decisions
| Choice | Why |
|---|---|
| ESP32 | Fast data and signal processing |
| 5-channel TCRT5000 array | Line detection across five points |
| PID control | Stable, accurate line following |
| Chassis length and centre of mass | Stability at speed |

## My role
I was responsible for **tuning the PID controller**.

## Status
Video will be added.

## Code
`line-follower/line-follower.ino` is a PID sketch **written afterwards as a reference**. It is not the competition code and has not been tested on hardware. Pins and gains are placeholders.

1. Check the pins and `LINE_READS_HIGH`.
2. Calibrate: sweep the sensors across the line for 5 seconds after power-on.
3. Tune `KP` first, then `KD`, and add `KI` only if needed.

## Practice track

I designed a line follower practice track so our team could train on it. It was modelled on competition tracks like the one below, with our own changes to improve it. These are the working sketches.

<img src="images/practice-track-sketches.jpg" width="400" alt="Paper sketches for the practice track">

## Competition track

<img src="images/competition-track.jpg" width="500" alt="Line follower competition track">
