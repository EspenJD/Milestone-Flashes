#pragma once

#include <Geode/Geode.hpp>

// Both leave the nodes the way they were, also if the next animation starts
// before this one has finished.

// A short pulse in red, yellow and green.
void flash(cocos2d::CCLabelBMFont* label);

// The label pulses in the colors of the rainbow, and the progress bar spins
// around the screen.
void celebrate(cocos2d::CCLabelBMFont* label, cocos2d::CCSprite* bar);
