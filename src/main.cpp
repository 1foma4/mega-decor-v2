#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class AutoDecorPopup : public geode::Popup {
protected:
    bool init() {
        if (!Popup::init(380.f, 240.f)) return false;

        this->setTitle("AUTO DECOR v0.1");

        auto label = CCLabelBMFont::create("Window ready! Next: Color Picker & Styles", "bigFont.fnt");
        label->setScale(0.45f);
        label->setPosition(m_mainLayer->getContentSize() / 2);
        m_mainLayer->addChild(label);

        return true;
    }

public:
    static AutoDecorPopup* create() {
        auto ret = new AutoDecorPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }
};

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        if (auto copyBtn = this->querySelector("copy-values-button")) {
            if (auto menu = copyBtn->getParent()) {
                auto spr = ButtonSprite::create("AUTO\nDECOR", 28, true, "bigFont.fnt", "GJ_button_04.png", 28.f, 0.35f);
                spr->setScale(0.75f);

                auto btn = CCMenuItemSpriteExtra::create(
                    spr,
                    this,
                    menu_selector(MyEditorUI::onAutoDecor)
                );
                btn->setID("auto-decor-button"_spr);
                btn->setPosition({ copyBtn->getPositionX() - 42.f, copyBtn->getPositionY() });
                menu->addChild(btn);
            }
        }

        return true;
    }

    void onAutoDecor(CCObject*) {
        AutoDecorPopup::create()->show();
    }
};
