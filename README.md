<div align="center">
  
<img src="logo.png" width="150" alt="Death Sound Randomizer Logo" />
  <h1>Death Sound Randomizer</h1>
  <p>A <em>Geometry Dash</em> mod for <strong>Geode</strong> by <strong>Orbital</strong>.</p>

  <p>
    <a href="https://github.io">Website</a> •
    <a href="https://github.com">Releases</a> •
    <a href="https://github.com">Report a Bug</a>
  </p>
</div>

---

## About
Tired of hearing the exact same explosion every time you crash? **Death Sound Randomizer** replaces the vanilla *Geometry Dash* death sound effect with a random audio clip from your own custom folder.

## Features
* **Random Sound Playback:** Picks a random `.mp3`, `.wav`, or `.ogg` file every time you crash.
* **Customizable Settings:** Toggle the mod on or off, choose whether to mute the default explosion sound, and open your `sounds` folder in one click.
* **Dual-Safe:** Prevents duplicate audio triggers when both icons crash at the same time in dual mode.
* **Offline Ready:** Works 100% offline using local audio files on your device.

## How to Use
1. Install **Death Sound Randomizer** via the **Geode** mod loader.
2. Open *Geometry Dash*, go to **Geode > Installed**, and open **Death Sound Randomizer**'s settings.
3. Click **Open Folder** to open your `sounds` directory.
4. Drop any `.mp3`, `.wav`, or `.ogg` sound effects into that folder.
5. Jump into any level and crash to hear them in action!

## Building from Source
1. Install the [Geode CLI](https://geode-sdk.org) and the **Geode SDK (`v6.1.0`)**.
2. Clone this repository:
   ```bash
   git clone https://github.com
   cd death-sound-randomizer
   ```
3. Build the `.geode` package:
   ```bash
   geode build
   ```

---

*Developed by **Orbital** ([GDOrbitMods](https://github.com)).*
