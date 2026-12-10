# F-16 Flight Dynamics Simulator

## Overview

A six-degree-of-freedom (6-DOF) flight dynamics simulator developed in C++ and integrated with Unreal Engine 5. The objective of this project is to simulate realistic aircraft flight behavior using nonlinear rigid-body equations of motion and aerodynamic data derived from NASA technical documentation.

The simulator calculates aerodynamic forces and moments using aerodynamic coefficient lookup tables and multidimensional interpolation. User inputs are translated into control surface deflections and throttle commands to simulate aircraft responses in a real-time 3D environment.

## Features

- Six-degree-of-freedom aircraft dynamics
- Nonlinear rigid-body equations of motion
- NASA-derived aerodynamic data
- Aerodynamic force and moment modeling
- lookup table interpolation
- Elevator, aileron, and rudder modeling
- Keyboard-based flight controls
- Real-time aircraft visualization in Unreal Engine 5

## Technologies Used

- C++
- Unreal Engine 5
- Numerical interpolation
- Flight dynamics modeling
- Computational aerodynamics

## Current Limitations

The leading-edge flaps are not currently implemented in the aerodynamic model. Their effects will be incorporated in a future update to improve the fidelity of the simulation.

## Future Development

- [ ] Leading-edge flap modeling
- [ ] Flight model verification and validation
- [ ] Flight control system development

## References

NASA F-16 aerodynamic technical documentation was used as the foundation for the aerodynamic model.
https://ntrs.nasa.gov/api/citations/19800005879/downloads/19800005879.pdf?utm_source=chatgpt.com 
