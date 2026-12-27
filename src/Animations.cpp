#include "Animations.hpp"

#include <array>
#include <initializer_list>
#include <span>

using namespace geode::prelude;

namespace {

// Tells our animations from those of the game and other mods.
constexpr int kAnimationTag = 0x534e4958;

constexpr std::array<ccColor3B, 5> kFlashColors{{
    {255, 50, 50}, {255, 255, 0}, {50, 255, 50}, {255, 50, 50}, {255, 255, 0},
}};
constexpr std::array<ccColor3B, 6> kRainbow{{
    {255, 0, 0}, {255, 165, 0}, {255, 255, 0}, {0, 255, 0}, {0, 100, 255}, {128, 0, 128},
}};

// Plays the parts at the same time.
template <class... Parts>
void play(CCNode* node, Parts*... parts) {
    auto animation = CCSpawn::create(parts..., nullptr);
    animation->setTag(kAnimationTag);
    node->runAction(animation);
}

CCSequence* tints(std::span<ccColor3B const> colors, ccColor3B normal, float seconds, float pause) {
    auto steps = CCArray::create();
    for (auto const& color : colors) {
        steps->addObject(CCTintTo::create(seconds, color.r, color.g, color.b));
        steps->addObject(CCDelayTime::create(pause));
    }
    steps->addObject(CCTintTo::create(seconds, normal.r, normal.g, normal.b));
    return CCSequence::create(steps);
}

CCSequence* pulses(std::initializer_list<float> factors, CCNode* node, float seconds, float lastSeconds) {
    // Another mod can have stretched the node, so the sides have their own scale.
    auto const x = node->getScaleX();
    auto const y = node->getScaleY();
    auto steps = CCArray::create();
    for (auto factor : factors) {
        steps->addObject(CCScaleTo::create(seconds, x * factor, y * factor));
    }
    steps->addObject(CCScaleTo::create(lastSeconds, x, y));
    return CCSequence::create(steps);
}

} // namespace

// Every animation ends with the normal look of the node, so going to its end
// gives that look back.
void finishAnimation(CCNode* node) {
    if (!node) return;
    if (auto running = static_cast<CCActionInterval*>(node->getActionByTag(kAnimationTag))) {
        running->update(1.f);
        node->stopAction(running);
    }
}

void flash(CCLabelBMFont* label) {
    if (!label) return;
    finishAnimation(label);
    play(label,
        tints(kFlashColors, label->getColor(), 0.1f, 0.05f),
        pulses({1.3f, 1.f, 1.3f, 1.f, 1.3f}, label, 0.1f, 0.05f));
}

void celebrate(CCLabelBMFont* label, CCSprite* bar) {
    if (label) {
        finishAnimation(label);
        play(label,
            tints(kRainbow, label->getColor(), 0.2f, 0.f),
            pulses({1.5f, 0.8f, 1.5f, 0.8f}, label, 0.15f, 0.2f));
    }

    if (!bar) return;
    finishAnimation(bar);
    auto const screen = CCDirector::get()->getWinSize();
    auto const flyTo = [&](float seconds, float x, float y) {
        return CCMoveTo::create(seconds, {screen.width * x, screen.height * y});
    };
    play(bar,
        tints(kRainbow, bar->getColor(), 0.2f, 0.f),
        pulses({1.3f, 0.7f, 1.3f, 0.7f}, bar, 0.15f, 0.2f),
        CCSequence::create(
            CCRotateBy::create(0.3f, 720.f),
            CCRotateBy::create(0.4f, -540.f),
            CCRotateBy::create(0.3f, 360.f),
            CCRotateTo::create(0.2f, bar->getRotation()),
            nullptr
        ),
        CCSequence::create(
            flyTo(0.3f, 0.2f, 0.7f),
            flyTo(0.4f, 0.8f, 0.3f),
            flyTo(0.3f, 0.8f, 0.7f),
            flyTo(0.4f, 0.2f, 0.3f),
            CCMoveTo::create(0.5f, bar->getPosition()),
            nullptr
        ));
}
