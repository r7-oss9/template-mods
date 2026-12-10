#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        if (auto label = typeinfo_cast<CCLabelBMFont*>(this->getChildByID("testmode-label"))) {
            label->setOpacity(0);
            label->setVisible(false);
        }
        return true;
    }
};
