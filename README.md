# Basic Cannon Ballistic Simulator (C11 + CI/CD)

![C11](https://img.shields.io/badge/Language-C11%20(-Wall%20-Werror)-00599C)
![CI](https://github.com/tastangh/BasicCannonSimWithCICD/actions/workflows/ci.yml/badge.svg)
![License](https://img.shields.io/badge/License-Unlicensed-lightgrey)

Modular C11 2D point-mass ballistic projectile simulator (`include/cannon_sim.h`, `src/cannon_sim.c`) with analytical impact-time/range verification, automated C unit tests, Makefile build, and dual GitLab CI + GitHub Actions pipelines. Fixes integer angle truncation (`int` vs. `double`), missing gravity factor in the quadratic impact discriminant, and inverted test assertion logic from the original prototype.

## Visual Proof

### Live C11 Simulator Trajectories (`v0 = 50 m/s`, `g = 9.81 m/s^2`, `15°–75°`)
![Ballistic Trajectories](docs/assets/ballistic-trajectories.png)

## System Architecture

```mermaid
flowchart LR
    A["CLI Args<br/>Angle (deg), Speed (m/s)"] --> B["CannonConfig<br/>include/cannon_sim.h"]
    B --> C["cannon_state_at & cannon_analytic_impact<br/>src/cannon_sim.c"]
    C --> D["CSV Trajectory Output<br/>time_s, x_m, y_m, vx, vy"]
    C --> E["C11 Test Suite<br/>tests/test_cannon.c (5/5)"]
```

## Repository Structure

```text
.
├── .github/workflows/ci.yml
├── .gitlab-ci.yml
├── docs/assets/
│   └── ballistic-trajectories.png
├── include/
│   └── cannon_sim.h
├── src/
│   ├── cannon_sim.c
│   └── main.c
├── tests/
│   └── test_cannon.c
├── Makefile
└── README.md
```

## Quick Start

```bash
# Build simulator and run C11 unit tests (-Wall -Wextra -Werror)
make all
make test

# Run simulation (default: 30 deg, 50 m/s) or specify <angle_deg> <speed_mps>
./build/cannon 45 50 | tail -n 5

# Clean build artifacts
make clean
```

## Verified Results & Benchmarks

Output from compiled `./build/cannon` (`v0 = 50 m/s`, `g = 9.81 m/s^2`, `dt = 0.01 s`, 5/5 C11 unit tests passing):

| Launch Angle | Impact Time (`s`) | Horizontal Range (`m`) | Apex Altitude (`m`) |
| :---: | :---: | :---: | :---: |
| `15°` | `2.64` | `127.42` | `8.54` |
| `30°` | `5.10` (`5.096840`) | `220.70` (`220.699644`) | `31.86` (`31.855250`) |
| `45°` | `7.21` | **`254.84`** (`254.841998`) | `63.71` |
| `60°` | `8.83` | `220.70` | `95.57` |
| `75°` | `9.85` | `127.42` | `118.89` |

## Limitations

- **Vacuum Point-Mass Model:** Assumes flat Earth, constant gravity (`9.81 m/s^2`), and zero aerodynamic drag or crosswind.

## License

No `LICENSE` file is currently present in this repository. All rights remain with the author unless an open-source license is added.
