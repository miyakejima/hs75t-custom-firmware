# Hs75tTool

This project is a custom, standalone software tool for the HS75T keyboard, built to completely replace the official proprietary driver.

## Current State & Achievements

We have successfully reverse-engineered the stock USB HID protocol for the HS75T and built a working foundation from scratch.

**Verified Working Features:**
- **Driverless Connection:** We are successfully communicating directly with the keyboard over standard USB HID without needing the official software installed.
- **Payload Encoding:** The tool successfully translates user actions into the exact proprietary binary format the hardware expects.
- **Fixed Delays:** We can record payloads with fixed delays between keypresses, transmit them to the keyboard, and the hardware successfully executes them exactly as recorded.
- **Flash Writing:** The initialization handshake, sector targeting (e.g., Sector `0x9500`), block writing, and exit routines are fully implemented and verified working.

This clean slate represents a massive milestone: a fully functioning, independent bridge to the HS75T hardware. The core engine works, meaning future development can focus purely on expanding features and building out the UI.

## Collaborative Reverse-Engineering Workflow

If you need to reverse-engineer a new feature or understand how the hardware handles a specific command, do not guess or hallucinate! You can actively collaborate with the human user to capture the real data.

**How to do this:**
1. Ask the user to open the original proprietary software.
2. Ask the user to perform the specific action in the official UI (e.g., "Please click 'Save Macro', 'Change Lighting', etc.").
3. While the user does this, you can write temporary scripts, sniff USB HID traffic, or monitor the original software's local files to capture exactly how the official driver implements the feature.
4. Use this captured, verified data to implement the feature in our custom tool.
