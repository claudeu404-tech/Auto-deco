#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
using namespace geode::prelude;

class $modify(DecoUI, EditorUI) {
    struct Fields { std::vector<Ref<GameObject>> made; };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        auto menu = CCMenu::create();
        auto add = [&](char const* text, SEL_MenuHandler handler, float y) {
            auto sprite = ButtonSprite::create(text);
            sprite->setScale(0.45f);
            auto button = CCMenuItemSpriteExtra::create(sprite, this, handler);
            button->setPosition({0.f, y});
            menu->addChild(button);
        };
        add("Glow", menu_selector(DecoUI::onGlow), 30.f);
        add("Pillars", menu_selector(DecoUI::onPillars), 0.f);
        add("Undo", menu_selector(DecoUI::onUndoDeco), -30.f);
        auto size = CCDirector::get()->getWinSize();
        menu->setPosition({45.f, size.height / 2});
        this->addChild(menu, 100);
        return true;
    }

    // Ставит декор (ID id) со сдвигом dy от каждого выбранного твёрдого блока
    void decorate(int id, float dy) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            Notification::create("Select blocks first")->show();
            return;
        }
        std::vector<CCPoint> spots;
        for (unsigned i = 0; i < selected->count(); ++i) {
            auto obj = static_cast<GameObject*>(selected->objectAtIndex(i));
            if (obj->m_objectType != GameObjectType::Solid) continue;
            spots.push_back(obj->getPosition() + ccp(0.f, dy));
        }
        m_fields->made.clear();
        for (auto const& spot : spots) {
            if (auto deco = m_editorLayer->createObject(id, spot, false)) {
                m_fields->made.push_back(deco);
            }
        }
        Notification::create(fmt::format("Added: {}", m_fields->made.size()))->show();
    }

    void onGlow(CCObject*) {
        this->decorate(Mod::get()->getSettingValue<int64_t>("glow-id"), 30.f);
    }
    void onPillars(CCObject*) {
        this->decorate(Mod::get()->getSettingValue<int64_t>("pillar-id"), -30.f);
    }
    void onUndoDeco(CCObject*) {
        this->deselectAll();
        for (auto& obj : m_fields->made) {
            if (m_editorLayer->m_objects->containsObject(obj)) {
                m_editorLayer->removeObject(obj, true);
            }
        }
        m_fields->made.clear();
    }
};
