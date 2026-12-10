#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

static void hideTestmodeInNode(CCNode* root) {
    if (!root) return;

    if (auto label = typeinfo_cast<CCLabelBMFont*>(root->getChildByID("testmode-label"))) {
        label->setOpacity(0);
        label->setVisible(false);
    }

    if (auto children = root->getChildren()) {
        for (auto* child : CCArrayExt<CCNode*>(children)) {
            if (auto label = typeinfo_cast<CCLabelBMFont*>(child)) {
                if (std::string_view(label->getString()) == "TESTMODE") {
                    label->setOpacity(0);
                    label->setVisible(false);
                }
            }
            hideTestmodeInNode(child);
        }
    }
}

class $modify(MyPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        hideTestmodeInNode(this);
        return true;
    }

    void startGame() {
        PlayLayer::startGame();
        hideTestmodeInNode(this);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        hideTestmodeInNode(this);
    }
};
