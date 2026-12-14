#include <Geode/Geode.hpp>
#include <Geode/modify/ShareLevelSettingsLayer.hpp>
#include <Geode/modify/ShareLevelLayer.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

class $modify(CustomShareSettingsLayer, ShareLevelSettingsLayer) {
    struct Fields {
        TextInput* m_passInput = nullptr;
        CCMenuItemToggler* m_removeCopyToggle = nullptr;
        bool m_removeCopy = false;
    };

    bool init(GJGameLevel* level) {
        if (!ShareLevelSettingsLayer::init(level)) return false;

        auto winSize = CCDirector::get()->getWinSize();

        // Place cleanly near the bottom of the ShareLevelSettingsLayer popup
        auto customMenu = CCMenu::create();
        customMenu->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 58.f });
        m_mainLayer->addChild(customMenu);

        // 1. "Remove Copy" toggle on the left
        auto offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
        auto onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
        offSprite->setScale(0.7f);
        onSprite->setScale(0.7f);

        m_fields->m_removeCopyToggle = CCMenuItemToggler::create(
            offSprite,
            onSprite,
            this,
            menu_selector(CustomShareSettingsLayer::onToggleRemoveCopy)
        );
        m_fields->m_removeCopyToggle->setPosition({ -85.f, 0.f });
        customMenu->addChild(m_fields->m_removeCopyToggle);

        auto removeLabel = CCLabelBMFont::create("Remove Copy", "bigFont.fnt");
        removeLabel->setScale(0.32f);
        removeLabel->setPosition({ -85.f, 20.f });
        customMenu->addChild(removeLabel);

        // 2. 6-digit password input on the right
        m_fields->m_passInput = TextInput::create(95.f, "6-Digit Pass");
        m_fields->m_passInput->setCommonFilter(CommonFilter::Uint);
        m_fields->m_passInput->setMaxCharCount(6);
        m_fields->m_passInput->setPosition({ 45.f, 0.f });
        m_fields->m_passInput->setScale(0.8f);
        customMenu->addChild(m_fields->m_passInput);

        auto passLabel = CCLabelBMFont::create("Password", "goldFont.fnt");
        passLabel->setScale(0.42f);
        passLabel->setPosition({ 45.f, 20.f });
        customMenu->addChild(passLabel);

        // Load existing level password state
        int currentPass = level->m_password.value();
        if (currentPass == 0) {
            m_fields->m_removeCopy = true;
            m_fields->m_removeCopyToggle->toggle(true);
            m_fields->m_passInput->setEnabled(false);
            m_fields->m_passInput->setVisible(false);
        } else if (currentPass > 1) {
            std::string passStr = std::to_string(currentPass);
            if (passStr.size() > 1) {
                m_fields->m_passInput->setString(passStr.substr(1));
            }
        }

        return true;
    }

    void onToggleRemoveCopy(CCObject* sender) {
        m_fields->m_removeCopy = !m_fields->m_removeCopy;

        if (m_fields->m_removeCopy) {
            m_fields->m_passInput->setString("");
            m_fields->m_passInput->setEnabled(false);
            m_fields->m_passInput->setVisible(false);
            m_level->m_password = 0;
        } else {
            m_fields->m_passInput->setEnabled(true);
            m_fields->m_passInput->setVisible(true);
            m_level->m_password = 1;
        }
    }

    void onClose(CCObject* sender) {
        if (m_fields->m_removeCopy) {
            m_level->m_password = 0;
        } else {
            std::string code = m_fields->m_passInput->getString();
            if (code.size() == 6) {
                if (auto parsed = numFromString<int>("1" + code)) {
                    m_level->m_password = parsed.unwrap();
                }
            } else if (code.empty()) {
                m_level->m_password = 1;
            } else {
                FLAlertLayer::create(
                    "Invalid Password",
                    "Please enter a full <cy>6-digit</c> password or leave it blank.",
                    "OK"
                )->show();
                return;
            }
        }

        ShareLevelSettingsLayer::onClose(sender);
    }
};

// Keep m_password from getting overwritten when pressing Share on the main screen
class $modify(KeepPasswordShareLayer, ShareLevelLayer) {
    void onShare(CCObject* sender) {
        int savedPass = m_level->m_password.value();
        ShareLevelLayer::onShare(sender);
        m_level->m_password = savedPass;
    }
};
