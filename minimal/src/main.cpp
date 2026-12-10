#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/UILayer.hpp>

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
                std::string_view text = label->getString();
                if (text.find("TESTMODE") != std::string_view::npos) {
                    label->setOpacity(0);
                    label->setVisible(false);
                }
            }
            hideTestmodeInNode(child);
        }
    }
}

class $modify(MyUILayer, UILayer) {
    bool init(GJBaseGameLayer* layer) {
        if (!UILayer::init(layer)) return false;
        hideTestmodeInNode(this);
        return true;
    }
};

class $modify(MyPlayLayer, PlayLayer) {
    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        hideTestmodeInNode(this);
    }
};
