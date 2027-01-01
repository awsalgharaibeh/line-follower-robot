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
Code and video will be added.
