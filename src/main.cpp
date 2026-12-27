#include "Animations.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

#include <algorithm>
#include <array>

using namespace geode::prelude;

namespace {

constexpr float kLevelEnd = 100.f;
constexpr std::array kMilestones{25.f, 50.f, 75.f, 90.f, 95.f, kLevelEnd};

} // namespace

class $modify(MilestonePlayLayer, PlayLayer) {
    struct Fields {
        // The highest percentage of this attempt. Before the first attempt it is
        // at the end, where no milestones are left.
        float m_reached = kLevelEnd;
    };

    void resetLevel() {
        auto& reached = m_fields->m_reached;
        // The game updates the progress bar while it resets, which is no progress.
        reached = kLevelEnd;
        finishAnimation(m_percentageLabel);
        finishAnimation(m_progressBar);
        PlayLayer::resetLevel();
        // A checkpoint or start position can be past some of the milestones.
        reached = this->getCurrentPercent();
    }

    // The game calls this in every frame.
    void updateProgressbar() {
        PlayLayer::updateProgressbar();
        // Platformer levels have no percentage.
        if (m_isPlatformer) return;

        auto& reached = m_fields->m_reached;
        auto const percent = this->getCurrentPercent();
        auto const next = std::ranges::upper_bound(kMilestones, reached);
        reached = std::max(reached, percent);
        if (next == kMilestones.end() || percent < *next) return;

        if (percent >= kLevelEnd && Mod::get()->getSettingValue<bool>("100-celebration")) {
            celebrate(m_percentageLabel, m_progressBar);
        }
        else {
            flash(m_percentageLabel);
        }
    }
};
