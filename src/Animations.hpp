#pragma once

#include <Geode/Geode.hpp>

// The animations leave the nodes the way they were, also if the next one starts
// before this one has finished. A missing node (nullptr) is skipped.

// A short pulse in red, yellow and green.
void flash(cocos2d::CCLabelBMFont* label);

// The label pulses in the colors of the rainbow, and the progress bar spins
// around the screen.
void celebrate(cocos2d::CCLabelBMFont* label, cocos2d::CCSprite* bar);

// Ends the animation of the node early, if it has one.
void finishAnimation(cocos2d::CCNode* node);
