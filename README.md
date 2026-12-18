# Striker Robot: Zero-Lift Helical Slip-Gear Shooting Mechanism

An elastically loaded, single-revolution mechanical launcher engineered for the **RoboManipal** Striker Robot in the **Technoxian RoboHockey Competition**. Designed to deliver an explosive horizontal impulse to standard hockey pucks with zero vertical loft.

<div align="center">
  <img src="media/shooting.gif" alt="Shooter Firing Loop" width="48%" />
  <img src="media/frame_shooter_rendered.png" alt="Striker Sub-Assembly" width="48%" />
</div>

---

## Core Engineering Constraint: The "Wild Shooting" Rule

In RoboHockey rules, hitting a puck out of the playing perimeter constitutes a **Wild Shooting Penalty**, resulting in an automatic penalty goal awarded to the opposing team.

* **Engineering Directive:** Catapults and rotary swinging paddles impart an angular velocity vector that easily lofts or chips the puck upward. The launcher must strictly constrain puck acceleration along a planar axis parallel to the floor ($0^\circ$ vertical lift).
* **Impulse Delivery:** The mechanism must impart a sustained linear shove to overcome the inertia of a regulation street hockey puck rather than a momentary elastic tap.

---

## Prototyping & Iteration Matrix

| Archetype | Working Principle | Key Advantage | Reason Scrapped |
| :--- | :--- | :--- | :--- |
| **Linear Solenoid** | Electromagnetic coil pulls/pushes an iron core plunger | Pure linear force vector ($0^\circ$ vertical lift); simple electrical trigger | **Inverse-Square Law:** Initial stroke pull is weakest where force is most needed; fails to accelerate a regulation street hockey puck. |
| **Spring Snail Cam** | DC motor rotates an eccentric cam to compress a spring-loaded plunger | Consistent velocity profile determined purely by the spring constant | **Winding Latency & Friction:** 0.5s–1.0s lag prevents on-demand firing; continuous sliding friction against the cam face wastes motor torque. |
| **Barrel Pipe Hinge** | Welded mild steel pipe pivot arm swinging in an arc | High tip speed and efficient mechanical energy transfer | **Arc Trajectory Risk:** Minor millimeter-level misalignments cause the arm foot to scoop the puck upward, violating the Wild Shooting rule. |
| **Helical Slip-Gear (Selected)** | Custom helical sector gear with an elastically tensioned linear rack | Decoupled motor RPM from release speed; zero firing latency; pure horizontal stroke | **Selected Implementation.** |

---

## Kinematic Architecture & Working Principle

The shooting mechanism functions as an elastically loaded rack-and-pinion launcher driven by a Johnson high-torque brushed DC motor and a custom helical sector gear.

![Kinematic CAD View](media/shooter.png)

```text
       [ Rack Armed / Limit Switch Depressed ]
                         │
                         ▼ (Trigger Command)
       [ Motor Drives Helical Sector Gear ]
                         │
                         ▼ (Smooth Sector Reached / Teeth Disengage)
       [ Rack Snaps Forward -> Zero-Lift Puck Impact ]
                         │
                         ▼ (Same Revolution: Sector Re-engages)
       [ Rack Retracted to Full Draw ]
                         │
                         ▼ (Limit Switch Closed at Hard Stop)
       [ Motor Braked / Launcher Armed for Next Shot ]
```

* **Helical Sector Engagement:** The motor drives a custom 3D-printed helical gear. Helical gear teeth distribute elastic shock loads across multiple contact faces simultaneously, operating smoother and quieter than standard straight spur gears under heavy tension.
* **Elastic Potential Energy Storage:** The sector gear retracts a linear rack carriage against heavy-duty rubber bands:
  $$E_p = \frac{1}{2} k \Delta x^2$$
* **Instantaneous Mechanical Release:** The sector gear features an intentional toothless gap. Once rotation reaches this cutout, the gear disengages completely from the rack, releasing the carriage with zero motor drivetrain inertia or back-EMF drag.
* **Single-Revolution Re-Cock Cycle:** Without reversing motor direction, the remaining active tooth sector sweeps around, catches the rack, and draws it back until the carriage trips a rear-mounted limit switch, cutting motor power and holding the primed position with zero holding current.

---

## Front Striker Plate & Defensive Claws

![Striker Plate Integration](media/shooter_plate.png)

* **V-Shaped Centering Profile:** The striking faceplate features an angled V-groove. Incoming pucks that make off-center contact are naturally channeled into the exact dead-center line of action, ensuring repeatable energy transfer without oblique deflections.
* **Integrated Ground Claws:** Low-profile steel wedge claws extend along the bottom forward edge. These ground-scraping points wedge under opponent chassis during pushing matches to break their wheel traction while maintaining unobstructed puck clearance.

---

## Fabrication & Manufacturing Specifications

<div align="center">
  <img src="media/printed_rack.jpeg" alt="3D Printed PETG Rack" width="48%" />
  <img src="media/limit_switch.jpeg" alt="Limit Switch Workbench Setup" width="48%" />
</div>

### Additive Manufacturing (FDM 3D Printing)

| Component | File | Material | Infill | Pattern | Nozzle | Layer Height | Walls | Rationale |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Helical Sector Gear** | [`gear.stl`](cad/stl/gear.stl) | **PETG** | 40% | Gyroid | 0.4 mm | 0.24 mm | 6 loops | High shear resistance across teeth; prevents brittle failure under shock loading. |
| **Linear Rack Carrier** | [`rack.stl`](cad/stl/rack.stl) | **PETG** | 40% | Gyroid | 0.4 mm | 0.24 mm | 6 loops | Absorbs cyclic deceleration shock when hitting the front travel stops. |
| **Base Guide Frame** | [`base.stl`](cad/stl/base.stl) | **PLA** | 40% | Gyroid | 0.4 mm | 0.24 mm | 4 loops | High tensile stiffness prevents carriage rail sagging under rubber band draw tension. |

> **Slicing Directive:** Print the helical sector gear flat on its gear face to ensure continuous extrusion perimeters wrap around the gear tooth profiles, maximizing tooth shear strength.

### Subtractive & Metal Fabrication

* **Laser Cutting:** Structural baseplate, motor brackets, chassis mounts, and rear guardrails were profile-cut from 3.0 mm – 4.0 mm Mild Steel (MS) sheet.

* **Permanent Welded Assemblies:**
  * **Defensive Claws & Frame:** Low-profile lift wedges and outer gussets are welded directly to the frame.

* **Modular Fastened Assemblies:**
  * **Motor Mounting Plate:** Attached to the chassis baseplate using steel fasteners, allowing rapid motor replacement, servicing, and gearing revisions without cutting or re-welding structural members.
  * **Rear Guardrails:** Mounted behind the main frame using removable fasteners. The modular design permits guardrail replacement and geometry changes while preventing pucks from entering the bot.

* **Tolerance Callouts:** A clearance gap of 0.5 mm – 1.0 mm was built into all laser-cut steel mating brackets to accommodate fabrication tolerances while maintaining smooth linear motion.

### DFM Revisions & Hardware Hardening

* **Capture Bolt & Hook Fillets:** Violent carriage deceleration caused the elastic bands to go slack and jump off open mounting posts, while cyclic shear forces caused early 3D-printed hooks to fatigue. Fillet radii were increased at the root to distribute bending stress, and a cross-axial steel bolt was added across the hook mouth to form a permanently captive loop.
* **Support Wheel Elimination:** Early CAD designs integrated N20 caster wheels beneath the carriage rail to prevent sag. Testing confirmed that high-infill structural PLA provided sufficient rigidity, allowing the removal of the wheels and reducing dead weight.

---

## Bill of Materials (BOM)

Full spreadsheet available in [`BOM.csv`](BOM.csv).

| Item | Part Name | Material / Specification | Qty | Function |
| :---: | :--- | :--- | :---: | :--- |
| **1** | Mild Steel Sheet | 3.0 mm – 4.0 mm MS Sheet ($1.0\,\text{m}^2$) | 1 | Laser-cut structural baseplate, motor bracket, and guardrails |
| **2** | M4 Fasteners | Steel Socket Head Cap Screws + Nuts | 8 | Chassis and structural frame assembly |
| **3** | M3 Fasteners | Steel Socket Head Cap Screws + Nuts | 4 | Limit switch mounting and auxiliary guide attachment |
| **4** | DC Geared Motor | Johnson 12V High-Torque Geared Motor | 1 | Drives helical sector gear for rack retraction |
| **5** | Elastic Bands | Heavy-Duty Elastic Bands (Multi-loop) | 1 Set | Mechanical potential energy storage ($E_p = \frac{1}{2} k \Delta x^2$) |
| **6** | Micro Limit Switch | KW11/KW12 Snap-Action SPDT (Straight Lever) | 1 | Rear stop detection; signals motor cutoff upon full rack retraction |
| **7** | 3D Printed Parts | Structural PLA / Impact-Resistant PETG | 1 Set | Helical sector gear, linear rack slider, base frame guide |

---

## Control Logic

The shooting cycle runs via a limit-switch guarded control loop executed by the onboard ESP32 (see also [`src/shooter_logic.c`](src/shooter_logic.c)):

```c
// ESP32 Limit-Switch Guarded Firing Loop
void trigger_shot(void) {
    ledcWrite(PWM_CH, 255);             // 1. Motor drives sector gear
    delay(150);                         // 2. Debounce past armed contact
    
    uint32_t t0 = millis();
    while (digitalRead(LIMIT_PIN) == HIGH && (millis() - t0 < 1500)) {
        // Wait for sector gear release and carriage re-cock
    }
    
    ledcWrite(PWM_CH, 0);               // 3. Hard cutoff & active brake
}
```

---

## Mechanism Demonstration

<video src="media/mechanism_view.mp4" controls="controls" width="100%"></video>

> *The demonstration shows the complete cycle: motor rotation under elastic draw tension, toothless slip-gear release, horizontal puck launch, and automatic limit-switch motor cutoff.* ([Watch `mechanism_view.mp4`](media/mechanism_view.mp4))

---

## Repository Structure

```text
├── README.md
├── BOM.csv
├── .gitignore
├── cad/
│   ├── step/
│   │   ├── frame.step
│   │   ├── guard_rail.step
│   │   ├── johnson_motor.step
│   │   └── shooter_frame_final.step
│   └── stl/
│       ├── base.stl
│       ├── gear.stl
│       └── rack.stl
├── src/
│   └── shooter_logic.c
└── media/
    ├── bot_assembly.jpeg
    ├── frame_shooter.png
    ├── frame_shooter_rendered.png
    ├── limit_switch.jpeg
    ├── mechanism_view.mp4
    ├── printed_rack.jpeg
    ├── shooter.png
    ├── shooter_plate.png
    └── shooting.gif
```
