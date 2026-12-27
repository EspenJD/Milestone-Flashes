# Milestone Percentage Flashes

A Geometry Dash mod that adds colorful visual celebrations when you reach progress milestones!

<img src="logo.png" width="150" alt="Milestone Percentage Flashes logo" />

## Features

- **Visual Milestone Celebrations**: Flash animations when you reach:
  - **25%**, **50%**, **75%**, **90%**, **95%** and **100%**.
- **Clean Integration**: The label returns to its original color and size after every animation
- **Every Attempt Counts**: Milestones flash again in each attempt, but only those you pass yourself, not the ones before a checkpoint or start position
- **100% Celebration**: Optional finale with the progress bar spinning, bouncing and flashing in rainbow colors (disabled by default)

## Installation

1. Download and install [Geode Mod Loader](https://geode-sdk.org/)
2. Download the latest release of this mod
3. Place the `.geode` file in your `geode/mods` folder
4. Launch Geometry Dash and enjoy the milestone celebrations!

## Settings

- **100% Celebration** (off by default): when you complete a level, the percentage label flashes in rainbow colors while the progress bar spins and bounces around the screen for about two seconds.

## Usage

Play any level normally. The percentage label flashes when you pass a milestone. The percentage has to be visible, which is an option of the game itself. Platformer levels have no percentage and therefore no milestones.

## Requirements

- Geometry Dash 2.2091 on Windows, Android, macOS or iOS
- Geode 6.2.0 or newer

## Build instructions
For more info, see [geode docs](https://docs.geode-sdk.org/getting-started/create-mod#build)
```sh
# Assuming you have the Geode CLI set up already
geode build
```

# Resources
* [Geode SDK Documentation](https://docs.geode-sdk.org/)
* [Geode SDK Source Code](https://github.com/geode-sdk/geode/)
* [Geode CLI](https://github.com/geode-sdk/cli)
* [Bindings](https://github.com/geode-sdk/bindings/)
* [Dev Tools](https://github.com/geode-sdk/DevTools)
