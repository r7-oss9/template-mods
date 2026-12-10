#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {
    void hideTestmodeLabel() {
        if (auto label = typeinfo_cast<CCLabelBMFont*>(this->getChildByID("testmode-label"))) {
            label->setOpacity(0);
            label->setVisible(false);
            return;
        }
        for (auto* child : CCArrayExt<CCNode*>(this->getChildren())) {
            if (auto label = typeinfo_cast<CCLabelBMFont*>(child)) {
                if (std::string_view(label->getString()) == "TESTMODE") {
                    label->setOpacity(0);
                    label->setVisible(false);
                    break;
                }
            }
        }
    }

    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;
        this->hideTestmodeLabel();
        return true;
    }

    void startGame() {
        PlayLayer::startGame();
        this->hideTestmodeLabel();
    }
};
