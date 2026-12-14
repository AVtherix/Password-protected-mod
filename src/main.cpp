#include <Geode/Geode.hpp>
#include <Geode/modify/ShareLevelLayer.hpp>
#include <Geode/ui/TextInput.hpp>

using namespace geode::prelude;

class $modify(CustomShareLevelLayer, ShareLevelLayer) {
    struct Fields {
        TextInput* m_passInput = nullptr;
        CCMenuItemToggler* m_removeCopyToggle = nullptr;
        bool m_removeCopy = false;
    };

    bool init(GJGameLevel* level) {
        if (!ShareLevelLayer::init(level)) return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto customMenu = CCMenu::create();
        customMenu->setPosition({ winSize.width / 2.f, winSize.height / 2.f - 35.f });
        m_mainLayer->addChild(customMenu);

        // 1. "Remove Copy" toggle button on the left
        auto offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
        auto onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
        offSprite->setScale(0.75f);
        onSprite->setScale(0.75f);

        m_fields->m_removeCopyToggle = CCMenuItemToggler::create(
            offSprite,
            onSprite,
            this,
            menu_selector(CustomShareLevelLayer::onToggleRemoveCopy)
        );
        m_fields->m_removeCopyToggle->setPosition({ -110.f, 0.f });
        customMenu->addChild(m_fields->m_removeCopyToggle);

        auto removeLabel = CCLabelBMFont::create("Remove Copy", "bigFont.fnt");
        removeLabel->setScale(0.35f);
        removeLabel->setPosition({ -110.f, 22.f });
        customMenu->addChild(removeLabel);

        // 2. 6-digit password input UI right next to it
        m_fields->m_passInput = TextInput::create(110.f, "6-Digit Pass");
        m_fields->m_passInput->setCommonFilter(CommonFilter::Uint);
        m_fields->m_passInput->setMaxCharCount(6);
        m_fields->m_passInput->setPosition({ 55.f, 0.f });
        m_fields->m_passInput->setScale(0.85f);
        customMenu->addChild(m_fields->m_passInput);

        auto passLabel = CCLabelBMFont::create("Password (6 Digits)", "goldFont.fnt");
        passLabel->setScale(0.42f);
        passLabel->setPosition({ 55.f, 22.f });
        customMenu->addChild(passLabel);

        // Pre-fill existing password or Remove Copy state from the level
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
        } else {
            m_fields->m_passInput->setEnabled(true);
            m_fields->m_passInput->setVisible(true);
        }
    }

    void onShare(CCObject* sender) {
        if (m_fields->m_removeCopy) {
            // 0 disables the copy button on the uploaded level
            m_level->m_password = 0;
        } else {
            std::string code = m_fields->m_passInput->getString();
            if (code.size() == 6) {
                if (auto parsed = numFromString<int>("1" + code)) {
                    m_level->m_password = parsed.unwrap();
                }
            } else if (code.empty()) {
                // 1 enables free copy with no password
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

        ShareLevelLayer::onShare(sender);
    }
};
