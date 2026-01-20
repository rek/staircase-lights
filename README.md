## Overview
This is a project to add a motion sensor and led lights in our staircase.

### Current parts
- some led lights (2835-12OD), that can already connect to the mains. they have some kind of transformer in the plug i guess? it is quite small and i plan to cut it between the plug and the small transformer thing in the wire
- seeed studio pir motion sensor at 3v
- 5v relay module (tongling 5vdc, jqc-3ff-s-z)
- arduino nano 5v
- 5v DC 1A wall adapter (2 wire output)

## Safety considerations

**⚠️ DANGER - MAINS VOLTAGE ⚠️**

This project involves working with mains voltage (230V AC), which can be **lethal**. Follow these safety guidelines:

### Critical safety rules
- **ALWAYS** disconnect power at the breaker before working on mains wiring
- **NEVER** work on live circuits
- Ensure all mains connections are properly insulated and enclosed in appropriate junction boxes

### relay considerations
- The JQC-3FF-S-Z relay should be rated for mains voltage switching (verify datasheet)
- Most relays have a maximum current rating - ensure your LED strip doesn't exceed it
- Use the Normally Open (NO) contacts of the relay for switching the mains
- Never touch relay contacts while powered

## schematic

### wiring overview

The system consists of two separate circuits:
1. **Low voltage circuit** (5V DC): Arduino, PIR sensor, relay coil
2. **High voltage circuit** (mains AC): LED strip power through relay contacts

### low voltage wiring (5V DC)

```
5V DC Adapter (2 wires):
  (+) wire ──┬─→ Arduino 5V pin
             └─→ Relay Module VCC

  (-) wire ──┬─→ Arduino GND
             ├─→ Relay Module GND
             └─→ PIR Sensor GND

Arduino Nano:
  3.3V  → PIR Sensor VCC
  GND   → Common GND (from adapter -)
  D2    → PIR Sensor OUT (data)
  D7    → Relay Module IN
  5V    → Shared with Relay VCC (from adapter +)

Relay Module (5V):
  VCC   → Shared with Arduino 5V (from adapter +)
  GND   → Common GND (from adapter -)
  IN    → Arduino D7

Note: Solder connections for the (+) and (-) wire splits
```

### high voltage wiring (mains AC)

**⚠️ LETHAL VOLTAGE - EXTREME CAUTION REQUIRED ⚠️**

```
Mains Plug (from LED strip):
  Live (L) → [CUT HERE] → Relay COM (Common)

Relay Contacts:
  COM → Connected to Live wire from plug
  NO (Normally Open) → Live wire going to LED transformer

LED Transformer:
  Live (in) → From Relay NO contact
  Neutral (in) → Direct from mains plug (not switched)
  Ground/Earth → Direct from mains plug (never switch this!)

  Output → LED strip (12V DC)
```

### Connection details

1. **5V DC Power Adapter** (2 wires):
   - Identify (+) and (-) with multimeter
   - (+) wire → Split (solder) to both Arduino 5V pin and Relay Module VCC
   - (-) wire → Split (solder) to common GND for Arduino, Relay, and PIR sensor

2. **PIR Motion Sensor** (3V):
   - VCC → Arduino 3.3V
   - GND → Common GND
   - OUT → Arduino D2 (or any digital pin)

3. **Relay Module** (5V coil, controls mains power):
   - VCC → 5V from adapter (+) - shared with Arduino 5V pin
   - GND → Common GND from adapter (-)
   - IN → Arduino D7 (signal pin to trigger relay)
   - COM → Mains LIVE wire (from plug)
   - NO → Mains LIVE wire (to LED transformer)
   - NC → Not connected

4. LED -> Power
	1. Use a 2-pin WAGO connector to connect neutral LED to neutral mains

 Notes: 
  - Both wires in the WAGO are **neutral only** (typically blue). 
  - You are **not switching neutral** anywhere — only LIVE goes through the relay.

**Power Distribution**:
   - Use soldered connections to split adapter (+) to Arduino 5V and Relay VCC
   - Use soldered connections to split adapter (-) to all GND connections
   - Insulate all soldered joints with heat shrink tubing
   - Keep all low voltage wiring isolated from mains circuit

### important notes

- Only the **LIVE** wire should be switched through the relay
- **NEUTRAL** and **GROUND/EARTH** wires must pass through directly without switching
- Never switch the ground/earth connection
- The relay electrically isolates the low voltage (Arduino) from high voltage (mains)
- Double-check all connections before applying power
- Use appropriate wire colors: Live=Brown/Black, Neutral=Blue, Earth=Green/Yellow

## KiCAD Schematic Tasks

**File location:** `./stairs.kicad_sch`
