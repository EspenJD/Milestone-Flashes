# Milestone Percentage Flashes

A Geometry Dash mod that adds colorful visual celebrations when you reach progress milestones!

<img src="logo.png" width="150" alt="Milestone Percentage Flashes logo" />

## Features

✨ **Visual Milestone Celebrations**: Flash animations when you reach:
- **25%**, **50%**, **75%**, **90%**, **95%**, and **100%** completion!

🎨 **Smooth Animations**: Uses Cocos2d-x CCTintTo and CCScaleTo for fluid color transitions and scaling effects

🔧 **Clean Integration**: Works seamlessly with existing UI, animations reset cleanly to original state

🎯 **Smart Retry Handling**: Milestone flags reset automatically when you die and retry, so you'll see celebrations again on new attempts

🎉 **Epic 100% Celebration**: Optional spectacular finale with progress bar spinning, bouncing, and rainbow effects (disabled by default)


## Installation

1. Download and install [Geode Mod Loader](https://geode-sdk.org/)
2. Download the latest release of this mod
3. Place the `.geode` file in your `geode/mods` folder
4. Launch Geometry Dash and enjoy the milestone celebrations!

## Settings

🎉 **100% Celebration** (Default: OFF)
- Enable this setting for an epic visual celebration when completing levels at 100%
- When enabled, the progress bar will spin rapidly, bounce around the screen, and flash rainbow colors
- The celebration includes synchronized animations on both the percentage label and progress bar
- Duration: ~3-4 seconds of spectacular effects before returning to normal

## Usage

Simply play any level normally! The mod will automatically detect when you reach milestone percentages and trigger the colorful flash animations on the percentage label.

**For regular milestones (25%, 50%, 75%, 90%, 95%):** No configuration needed - just play and enjoy!

**For 100% celebration:** Enable the "100% Celebration" setting in mod options for the full spectacular finale experience.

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
