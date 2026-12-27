# Changelog

## Planned
- Custom milestone values
	- Add more, remove and configure your own percentage thresholds

## v1.2.0
- Updated for Geometry Dash 2.2091 and Geode 6.2.0
- Added a flash at 100%
- Added the 100% Celebration setting: the progress bar spins and bounces around the screen when you complete a level (off by default)
- Fixed milestones only flashing in the first attempt after entering a level
- Fixed milestones before a checkpoint or start position flashing as soon as the attempt starts
- Platformer levels are left alone, because they have no percentage
- Node IDs is no longer required

## v1.0.0 - Initial Release
- Added milestone flash animations at 25%, 50%, 75%, 90%, and 95% progress
- Added colorful visual effects with red, yellow, and green color sequences
- Added smooth scaling animations that reset to original size
- Implemented reliable milestone detection across all level types
- Fixed percentage label scale not resetting after animations
- Fixed excessive debug logging for cleaner output
- Fixed fallback progress calculation warnings
