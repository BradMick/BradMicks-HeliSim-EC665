# Changelog

## 1.2.0.0

**Requires HeliSim Core 1.4.0.**

- Flies on HeliSim's new physics rotor: the disc tilts as one, flap back comes from the
  rotor itself, and per-blade inflow asks for forward cyclic as speed builds. Rotor tables
  and fuselage drag refit to the Tiger's torque and attitude data.
- Stability augmentation, attitude hold and position hold gains reduced for the Tiger's
  weight - no more pitch or roll oscillation in the holds, including position hold in a
  high-power climb.
- Barometric altitude hold now has the same authority as radar altitude hold.
- Auto pedal swings less into nose-to-tail flight and in the hover.
- Getting out leaves the aircraft running; Engine off from the action menu shuts it down
  (Core 1.4.0).

## 1.1.3.2

- Cyclic authority raised and evened out: roll and pitch now rate the same per unit stick.

## 1.1.3.1

- Power-on autorotations work: full-down collective unloads the engines in forward flight.
- Horizontal stabilizer carries downforce in cruise; pitch stays stable at every speed.
