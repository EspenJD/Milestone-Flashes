#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <array>

using namespace geode::prelude;

namespace {
    // Milestones that trigger a flash, in ascending order. The final entry (100%)
    // additionally triggers the celebration if enabled in settings.
    constexpr std::array<float, 6> kMilestones = { 25.0f, 50.0f, 75.0f, 90.0f, 95.0f, 100.0f };
}

class $modify(MilestonePlayLayer, PlayLayer) {
    struct Fields {
        std::array<bool, kMilestones.size()> milestoneHit{};
        bool hasDied = false;
        int labelFindAttempts = 0;
        bool fallbackWarningLogged = false;

        CCLabelBMFont* percentLabel = nullptr;
        ccColor3B originalColor = { 255, 255, 255 };
        float originalScale = 1.0f;

        CCSprite* progressBar = nullptr;
        ccColor3B pbOriginalColor = { 255, 255, 255 };
        float pbOriginalScale = 1.0f;
        CCPoint pbOriginalPosition = { 0, 0 };
    };

public:
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        findPercentageLabel();
        findProgressBar();
    }

    void update(float dt) {
        PlayLayer::update(dt);

        if (!m_fields->percentLabel) {
            findPercentageLabel();
        }
        if (m_fields->percentLabel) {
            checkMilestones();
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        PlayLayer::destroyPlayer(player, object);
        m_fields->hasDied = true;
    }

    void resetLevel() {
        // Only reset milestone flags if the player actually died in the previous attempt
        if (m_fields->hasDied) {
            m_fields->milestoneHit.fill(false);
        }

        PlayLayer::resetLevel();
        m_fields->hasDied = false;
    }

private:
    void findPercentageLabel() {
        m_fields->labelFindAttempts++;

        // Method 1: direct member access (most reliable)
        if (m_percentageLabel) {
            m_fields->percentLabel = m_percentageLabel;
            m_fields->originalColor = m_percentageLabel->getColor();
            m_fields->originalScale = m_percentageLabel->getScale();
            return;
        }

        // Method 2: node ID access (using geode.node-ids)
        if (auto labelNode = typeinfo_cast<CCLabelBMFont*>(this->getChildByID("percentage-label"))) {
            m_fields->percentLabel = labelNode;
            m_fields->originalColor = labelNode->getColor();
            m_fields->originalScale = labelNode->getScale();
            return;
        }

        if (m_fields->labelFindAttempts == 10) {
            log::warn("Could not find percentage label after {} attempts", m_fields->labelFindAttempts);
        }
    }

    void findProgressBar() {
        if (auto barNode = typeinfo_cast<CCSprite*>(this->getChildByID("progress-bar"))) {
            m_fields->progressBar = barNode;
            m_fields->pbOriginalColor = barNode->getColor();
            m_fields->pbOriginalScale = barNode->getScale();
            m_fields->pbOriginalPosition = barNode->getPosition();
        }
    }

    void checkMilestones() {
        float percentage = getCurrentProgress();

        // Flash at most one milestone per frame, lowest first
        for (size_t i = 0; i < kMilestones.size(); i++) {
            bool isFinal = i == kMilestones.size() - 1;
            bool reached = isFinal ? percentage >= kMilestones[i] : percentage > kMilestones[i];
            if (!reached || m_fields->milestoneHit[i]) {
                continue;
            }

            m_fields->milestoneHit[i] = true;
            flashPercentageLabel();

            if (isFinal && Mod::get()->getSettingValue<bool>("100-celebration")) {
                celebrate100Percent();
            }
            break;
        }
    }

    float getCurrentProgress() {
        float percentage = this->getCurrentPercent();

        // Fallback calculation if getCurrentPercent() returns 0 or an invalid value
        if (percentage <= 0.0f && m_player1 && m_endPortal) {
            float playerX = m_player1->getPositionX();
            float levelLength = m_endPortal->getPositionX();

            if (levelLength > 0.0f) {
                percentage = std::clamp((playerX / levelLength) * 100.0f, 0.0f, 100.0f);

                if (!m_fields->fallbackWarningLogged) {
                    log::debug("Using fallback progress calculation. Player: {}, Level: {}",
                        playerX, levelLength);
                    m_fields->fallbackWarningLogged = true;
                }
            }
        }
        return percentage;
    }

    void flashPercentageLabel() {
        if (!m_fields->percentLabel) {
            return;
        }

        m_fields->percentLabel->stopAllActions();

        // Validate original color - if all zeros, use white as fallback
        if (m_fields->originalColor.r == 0 && m_fields->originalColor.g == 0 && m_fields->originalColor.b == 0) {
            m_fields->originalColor = { 255, 255, 255 };
        }

        auto scaleUp = CCScaleTo::create(0.1f, m_fields->originalScale * 1.3f);
        auto scaleDown = CCScaleTo::create(0.1f, m_fields->originalScale);
        auto scaleReset = CCScaleTo::create(0.05f, m_fields->originalScale);
        auto flashRed = CCTintTo::create(0.1f, 255, 50, 50);
        auto flashYellow = CCTintTo::create(0.1f, 255, 255, 0);
        auto flashGreen = CCTintTo::create(0.1f, 50, 255, 50);
        auto flashOriginal = CCTintTo::create(0.1f,
            m_fields->originalColor.r, m_fields->originalColor.g, m_fields->originalColor.b);
        auto delay = CCDelayTime::create(0.05f);

        auto colorSequence = CCSequence::create(
            flashRed, delay,
            flashYellow, delay,
            flashGreen, delay,
            flashRed, delay,
            flashYellow, delay,
            flashOriginal,
            nullptr
        );

        auto scaleSequence = CCSequence::create(
            scaleUp, scaleDown,
            scaleUp, scaleDown,
            scaleUp, scaleReset,
            nullptr
        );

        // Run both animations simultaneously
        m_fields->percentLabel->runAction(colorSequence);
        m_fields->percentLabel->runAction(scaleSequence);
    }

    void celebrate100Percent() {
        if (!m_fields->percentLabel || !m_fields->progressBar) {
            log::warn("Cannot celebrate 100% - label or progress bar is null");
            return;
        }

        m_fields->percentLabel->stopAllActions();
        m_fields->progressBar->stopAllActions();

        // Validate original colors
        if (m_fields->originalColor.r == 0 && m_fields->originalColor.g == 0 && m_fields->originalColor.b == 0) {
            m_fields->originalColor = { 255, 255, 255 };
        }
        if (m_fields->pbOriginalColor.r == 0 && m_fields->pbOriginalColor.g == 0 && m_fields->pbOriginalColor.b == 0) {
            m_fields->pbOriginalColor = { 255, 255, 255 };
        }

        // Rainbow color animations for percentage label
        auto labelRed = CCTintTo::create(0.2f, 255, 0, 0);
        auto labelOrange = CCTintTo::create(0.2f, 255, 165, 0);
        auto labelYellow = CCTintTo::create(0.2f, 255, 255, 0);
        auto labelGreen = CCTintTo::create(0.2f, 0, 255, 0);
        auto labelBlue = CCTintTo::create(0.2f, 0, 100, 255);
        auto labelPurple = CCTintTo::create(0.2f, 128, 0, 128);
        auto labelReset = CCTintTo::create(0.2f,
            m_fields->originalColor.r, m_fields->originalColor.g, m_fields->originalColor.b);

        auto labelScaleUp = CCScaleTo::create(0.15f, m_fields->originalScale * 1.5f);
        auto labelScaleDown = CCScaleTo::create(0.15f, m_fields->originalScale * 0.8f);
        auto labelScaleReset = CCScaleTo::create(0.2f, m_fields->originalScale);

        // Progress bar rainbow colors
        auto pbRed = CCTintTo::create(0.2f, 255, 0, 0);
        auto pbOrange = CCTintTo::create(0.2f, 255, 165, 0);
        auto pbYellow = CCTintTo::create(0.2f, 255, 255, 0);
        auto pbGreen = CCTintTo::create(0.2f, 0, 255, 0);
        auto pbBlue = CCTintTo::create(0.2f, 0, 100, 255);
        auto pbPurple = CCTintTo::create(0.2f, 128, 0, 128);
        auto pbColorReset = CCTintTo::create(0.2f,
            m_fields->pbOriginalColor.r, m_fields->pbOriginalColor.g, m_fields->pbOriginalColor.b);

        auto pbScaleUp = CCScaleTo::create(0.15f, m_fields->pbOriginalScale * 1.3f);
        auto pbScaleDown = CCScaleTo::create(0.15f, m_fields->pbOriginalScale * 0.7f);
        auto pbScaleReset = CCScaleTo::create(0.2f, m_fields->pbOriginalScale);

        // Progress bar rotation animations (fast spinning)
        auto pbRotate1 = CCRotateBy::create(0.3f, 720);
        auto pbRotate2 = CCRotateBy::create(0.4f, -540);
        auto pbRotate3 = CCRotateBy::create(0.3f, 360);
        auto pbRotateReset = CCRotateTo::create(0.2f, 0);

        // Progress bar bouncing movement (random positions within safe bounds)
        auto screenSize = CCDirector::sharedDirector()->getWinSize();
        float safeX1 = screenSize.width * 0.2f;
        float safeX2 = screenSize.width * 0.8f;
        float safeY1 = screenSize.height * 0.3f;
        float safeY2 = screenSize.height * 0.7f;

        auto pbMove1 = CCMoveTo::create(0.3f, CCPoint(safeX1, safeY2));
        auto pbMove2 = CCMoveTo::create(0.4f, CCPoint(safeX2, safeY1));
        auto pbMove3 = CCMoveTo::create(0.3f, CCPoint(safeX2, safeY2));
        auto pbMove4 = CCMoveTo::create(0.4f, CCPoint(safeX1, safeY1));
        auto pbMoveReset = CCMoveTo::create(0.5f, m_fields->pbOriginalPosition);

        auto labelColorSequence = CCSequence::create(
            labelRed, labelOrange, labelYellow, labelGreen, labelBlue, labelPurple, labelReset, nullptr
        );
        auto labelScaleSequence = CCSequence::create(
            labelScaleUp, labelScaleDown, labelScaleUp, labelScaleDown, labelScaleReset, nullptr
        );
        auto pbColorSequence = CCSequence::create(
            pbRed, pbOrange, pbYellow, pbGreen, pbBlue, pbPurple, pbColorReset, nullptr
        );
        auto pbScaleSequence = CCSequence::create(
            pbScaleUp, pbScaleDown, pbScaleUp, pbScaleDown, pbScaleReset, nullptr
        );
        auto pbRotationSequence = CCSequence::create(
            pbRotate1, pbRotate2, pbRotate3, pbRotateReset, nullptr
        );
        auto pbMovementSequence = CCSequence::create(
            pbMove1, pbMove2, pbMove3, pbMove4, pbMoveReset, nullptr
        );

        m_fields->percentLabel->runAction(labelColorSequence);
        m_fields->percentLabel->runAction(labelScaleSequence);

        m_fields->progressBar->runAction(pbColorSequence);
        m_fields->progressBar->runAction(pbScaleSequence);
        m_fields->progressBar->runAction(pbRotationSequence);
        m_fields->progressBar->runAction(pbMovementSequence);
    }
};
