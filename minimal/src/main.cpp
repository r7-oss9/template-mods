#include <Geode/Geode.hpp>

using namespace geode::prelude;
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(MyPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (auto label = typeinfo_cast<CCLabelBMFont*>(this->getChildByID("testmode-label"))) {
            label->setOpacity(25); // ~90% transparent (use label->setVisible(false); to hide completely)
        }
        return true;
    }
};
