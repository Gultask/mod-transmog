/*
 * Shapeshift Transmog Scripts
 * NPC Gossip, Player Hooks, and Unit Scripts for Shapeshift Transmogrification
 */

#include "ShapeshiftTransmog.h"
#include "Chat.h"
#include "ScriptedCreature.h"
#include "DatabaseEnv.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "SpellAuraDefines.h"
#include "SpellAuras.h"
#include "SpellInfo.h"

#define sSST sShapeshiftTransmog

// Localized strings for the gossip menus
const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_GREETING = {
    {LOCALE_enUS, "I can assist you with attuning your form to the various schools of druidic magic, if you please."},
    {LOCALE_koKR, "원하신다면 다양한 드루이드 마법 학파에 맞게 당신의 변신을 조율하는 것을 도와드릴 수 있습니다."},
    {LOCALE_frFR, "Je peux vous aider à accorder votre forme aux différentes écoles de magie druidique, si vous le souhaitez."},
    {LOCALE_deDE, "Ich kann dir helfen, deine Gestalt auf die verschiedenen Schulen der druidischen Magie abzustimmen, wenn du möchtest."},
    {LOCALE_zhCN, "如果您愿意，我可以帮助您将变形与各种德鲁伊魔法流派相协调。"},
    {LOCALE_zhTW, "如果您願意，我可以幫助您將變形與各種德魯伊魔法流派相協調。"},
    {LOCALE_esES, "Puedo ayudarte a sintonizar tu forma con las diversas escuelas de magia druídica, si lo deseas."},
    {LOCALE_esMX, "Puedo ayudarte a sintonizar tu forma con las diversas escuelas de magia druídica, si lo deseas."},
    {LOCALE_ruRU, "Я могу помочь вам настроить вашу форму на различные школы друидической магии, если пожелаете."}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_CHOOSE_FORM = {
    {LOCALE_enUS, "Choose which form you wish to transmog:"},
    {LOCALE_koKR, "변형할 형태를 선택하세요:"},
    {LOCALE_frFR, "Choisissez quelle forme vous souhaitez transmogrifier :"},
    {LOCALE_deDE, "Wähle, welche Gestalt du transmogrieren möchtest:"},
    {LOCALE_zhCN, "选择您要幻化的形态："},
    {LOCALE_zhTW, "選擇您要幻化的形態："},
    {LOCALE_esES, "Elige qué forma deseas transfigurar:"},
    {LOCALE_esMX, "Elige qué forma deseas transfigurar:"},
    {LOCALE_ruRU, "Выберите форму для трансмогрификации:"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_CAT_FORM = {
    {LOCALE_enUS, "Cat Form"},
    {LOCALE_koKR, "고양이 변신"},
    {LOCALE_frFR, "Forme de félin"},
    {LOCALE_deDE, "Katzengestalt"},
    {LOCALE_zhCN, "猎豹形态"},
    {LOCALE_zhTW, "獵豹形態"},
    {LOCALE_esES, "Forma felina"},
    {LOCALE_esMX, "Forma felina"},
    {LOCALE_ruRU, "Облик кошки"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_BEAR_FORM = {
    {LOCALE_enUS, "Bear Form"},
    {LOCALE_koKR, "곰 변신"},
    {LOCALE_frFR, "Forme d'ours"},
    {LOCALE_deDE, "Bärengestalt"},
    {LOCALE_zhCN, "巨熊形态"},
    {LOCALE_zhTW, "巨熊形態"},
    {LOCALE_esES, "Forma de oso"},
    {LOCALE_esMX, "Forma de oso"},
    {LOCALE_ruRU, "Облик медведя"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_AQUATIC_FORM = {
    {LOCALE_enUS, "Aquatic Form"},
    {LOCALE_koKR, "수중 변신"},
    {LOCALE_frFR, "Forme aquatique"},
    {LOCALE_deDE, "Wassergestalt"},
    {LOCALE_zhCN, "水栖形态"},
    {LOCALE_zhTW, "水棲形態"},
    {LOCALE_esES, "Forma acuática"},
    {LOCALE_esMX, "Forma acuática"},
    {LOCALE_ruRU, "Водный облик"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_TRAVEL_FORM = {
    {LOCALE_enUS, "Travel Form"},
    {LOCALE_koKR, "여행 변신"},
    {LOCALE_frFR, "Forme de voyage"},
    {LOCALE_deDE, "Reisegestalt"},
    {LOCALE_zhCN, "旅行形态"},
    {LOCALE_zhTW, "旅行形態"},
    {LOCALE_esES, "Forma de viaje"},
    {LOCALE_esMX, "Forma de viaje"},
    {LOCALE_ruRU, "Походный облик"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_FLIGHT_FORM = {
    {LOCALE_enUS, "Flight Form"},
    {LOCALE_koKR, "비행 변신"},
    {LOCALE_frFR, "Forme de vol"},
    {LOCALE_deDE, "Fluggestalt"},
    {LOCALE_zhCN, "飞行形态"},
    {LOCALE_zhTW, "飛行形態"},
    {LOCALE_esES, "Forma de vuelo"},
    {LOCALE_esMX, "Forma de vuelo"},
    {LOCALE_ruRU, "Облик полёта"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_MOONKIN_FORM = {
    {LOCALE_enUS, "Moonkin Form"},
    {LOCALE_koKR, "달빛야수 변신"},
    {LOCALE_frFR, "Forme de sélénien"},
    {LOCALE_deDE, "Mondkingestalt"},
    {LOCALE_zhCN, "枭兽形态"},
    {LOCALE_zhTW, "梟獸形態"},
    {LOCALE_esES, "Forma de lechúcico lunar"},
    {LOCALE_esMX, "Forma de lechúcico lunar"},
    {LOCALE_ruRU, "Облик лунника"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_TREE_FORM = {
    {LOCALE_enUS, "Tree of Life"},
    {LOCALE_koKR, "생명의 나무"},
    {LOCALE_frFR, "Arbre de vie"},
    {LOCALE_deDE, "Baum des Lebens"},
    {LOCALE_zhCN, "生命之树"},
    {LOCALE_zhTW, "生命之樹"},
    {LOCALE_esES, "Árbol de Vida"},
    {LOCALE_esMX, "Árbol de Vida"},
    {LOCALE_ruRU, "Древо жизни"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_NO_UNLOCKS = {
    {LOCALE_enUS, "You have not unlocked any appearances for this form yet."},
    {LOCALE_koKR, "이 형태에 대해 잠금 해제된 외형이 아직 없습니다."},
    {LOCALE_frFR, "Vous n'avez pas encore débloqué d'apparences pour cette forme."},
    {LOCALE_deDE, "Du hast noch keine Erscheinungen für diese Gestalt freigeschaltet."},
    {LOCALE_zhCN, "您尚未为此形态解锁任何外观。"},
    {LOCALE_zhTW, "您尚未為此形態解鎖任何外觀。"},
    {LOCALE_esES, "Aún no has desbloqueado apariencias para esta forma."},
    {LOCALE_esMX, "Aún no has desbloqueado apariencias para esta forma."},
    {LOCALE_ruRU, "Вы ещё не разблокировали облики для этой формы."}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_CURRENT = {
    {LOCALE_enUS, "[Current]"},
    {LOCALE_koKR, "[현재]"},
    {LOCALE_frFR, "[Actuel]"},
    {LOCALE_deDE, "[Aktuell]"},
    {LOCALE_zhCN, "[当前]"},
    {LOCALE_zhTW, "[當前]"},
    {LOCALE_esES, "[Actual]"},
    {LOCALE_esMX, "[Actual]"},
    {LOCALE_ruRU, "[Текущий]"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_REMOVE = {
    {LOCALE_enUS, "Remove transmog from this form"},
    {LOCALE_koKR, "이 형태의 변형 제거"},
    {LOCALE_frFR, "Supprimer la transmogrification de cette forme"},
    {LOCALE_deDE, "Transmogrifikation von dieser Gestalt entfernen"},
    {LOCALE_zhCN, "移除此形态的幻化"},
    {LOCALE_zhTW, "移除此形態的幻化"},
    {LOCALE_esES, "Quitar transfiguración de esta forma"},
    {LOCALE_esMX, "Quitar transfiguración de esta forma"},
    {LOCALE_ruRU, "Удалить трансмогрификацию с этой формы"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_BACK = {
    {LOCALE_enUS, "Back..."},
    {LOCALE_koKR, "뒤로..."},
    {LOCALE_frFR, "Retour..."},
    {LOCALE_deDE, "Zurück..."},
    {LOCALE_zhCN, "返回..."},
    {LOCALE_zhTW, "返回..."},
    {LOCALE_esES, "Atrás..."},
    {LOCALE_esMX, "Atrás..."},
    {LOCALE_ruRU, "Назад..."}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_NEXT_PAGE = {
    {LOCALE_enUS, "Next Page"},
    {LOCALE_koKR, "다음 페이지"},
    {LOCALE_frFR, "Page suivante"},
    {LOCALE_deDE, "Nächste Seite"},
    {LOCALE_zhCN, "下一页"},
    {LOCALE_zhTW, "下一頁"},
    {LOCALE_esES, "Página siguiente"},
    {LOCALE_esMX, "Página siguiente"},
    {LOCALE_ruRU, "Следующая страница"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_PREV_PAGE = {
    {LOCALE_enUS, "Previous Page"},
    {LOCALE_koKR, "이전 페이지"},
    {LOCALE_frFR, "Page précédente"},
    {LOCALE_deDE, "Vorherige Seite"},
    {LOCALE_zhCN, "上一页"},
    {LOCALE_zhTW, "上一頁"},
    {LOCALE_esES, "Página anterior"},
    {LOCALE_esMX, "Página anterior"},
    {LOCALE_ruRU, "Предыдущая страница"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_APPLIED = {
    {LOCALE_enUS, "Your shapeshift form has been transmogrified!"},
    {LOCALE_koKR, "당신의 변신 형태가 변형되었습니다!"},
    {LOCALE_frFR, "Votre forme de métamorphose a été transmogrifiée !"},
    {LOCALE_deDE, "Deine Gestaltwandlerform wurde transmogriert!"},
    {LOCALE_zhCN, "您的变形形态已幻化！"},
    {LOCALE_zhTW, "您的變形形態已幻化！"},
    {LOCALE_esES, "¡Tu forma de cambiaformas ha sido transfigurada!"},
    {LOCALE_esMX, "¡Tu forma de cambiaformas ha sido transfigurada!"},
    {LOCALE_ruRU, "Ваш облик был трансмогрифицирован!"}
};

const std::unordered_map<LocaleConstant, std::string> SSTMOG_TEXT_REMOVED = {
    {LOCALE_enUS, "Transmog removed from your shapeshift form."},
    {LOCALE_koKR, "변신 형태에서 변형이 제거되었습니다."},
    {LOCALE_frFR, "La transmogrification a été retirée de votre forme de métamorphose."},
    {LOCALE_deDE, "Transmogrifikation von deiner Gestaltwandlerform entfernt."},
    {LOCALE_zhCN, "变形形态的幻化已移除。"},
    {LOCALE_zhTW, "變形形態的幻化已移除。"},
    {LOCALE_esES, "La transfiguración ha sido eliminada de tu forma de cambiaformas."},
    {LOCALE_esMX, "La transfiguración ha sido eliminada de tu forma de cambiaformas."},
    {LOCALE_ruRU, "Трансмогрификация удалена с вашего облика."}
};

std::string GetSSTLocaleText(LocaleConstant locale, const std::unordered_map<LocaleConstant, std::string>& textMap)
{
    auto it = textMap.find(locale);
    if (it != textMap.end())
        return it->second;

    // Fallback to English
    it = textMap.find(LOCALE_enUS);
    if (it != textMap.end())
        return it->second;

    return "";
}

std::string GetFormText(LocaleConstant locale, ShapeshiftTransmogFormType formType)
{
    switch (formType)
    {
        case SSTMOG_TYPE_CAT:
            return GetSSTLocaleText(locale, SSTMOG_TEXT_CAT_FORM);
        case SSTMOG_TYPE_BEAR:
            return GetSSTLocaleText(locale, SSTMOG_TEXT_BEAR_FORM);
        case SSTMOG_TYPE_AQUATIC:
            return GetSSTLocaleText(locale, SSTMOG_TEXT_AQUATIC_FORM);
        case SSTMOG_TYPE_TRAVEL:
            return GetSSTLocaleText(locale, SSTMOG_TEXT_TRAVEL_FORM);
        case SSTMOG_TYPE_FLIGHT:
            return GetSSTLocaleText(locale, SSTMOG_TEXT_FLIGHT_FORM);
        case SSTMOG_TYPE_MOONKIN:
            return GetSSTLocaleText(locale, SSTMOG_TEXT_MOONKIN_FORM);
        case SSTMOG_TYPE_TREE:
            return GetSSTLocaleText(locale, SSTMOG_TEXT_TREE_FORM);
        default:
            return "Unknown";
    }
}

// Form icons for the gossip menu
std::string GetFormIcon(ShapeshiftTransmogFormType formType)
{
    switch (formType)
    {
        case SSTMOG_TYPE_CAT:
            return "|TInterface/ICONS/Ability_Druid_CatForm:30:30:-18:0|t";
        case SSTMOG_TYPE_BEAR:
            return "|TInterface/ICONS/Ability_Racial_BearForm:30:30:-18:0|t";
        case SSTMOG_TYPE_AQUATIC:
            return "|TInterface/ICONS/Ability_Druid_AquaticForm:30:30:-18:0|t";
        case SSTMOG_TYPE_TRAVEL:
            return "|TInterface/ICONS/Ability_Druid_TravelForm:30:30:-18:0|t";
        case SSTMOG_TYPE_FLIGHT:
            return "|TInterface/ICONS/Ability_Druid_FlightForm:30:30:-18:0|t";
        case SSTMOG_TYPE_MOONKIN:
            return "|TInterface/ICONS/Spell_Nature_ForceOfNature:30:30:-18:0|t";
        case SSTMOG_TYPE_TREE:
            return "|TInterface/ICONS/Ability_Druid_TreeofLife:30:30:-18:0|t";
        default:
            return "";
    }
}

class npc_shapeshift_transmogrifier : public CreatureScript
{
public:
    npc_shapeshift_transmogrifier() : CreatureScript("npc_shapeshift_transmogrifier") { }

    struct npc_shapeshift_transmogrifierAI : ScriptedAI
    {
        npc_shapeshift_transmogrifierAI(Creature* creature) : ScriptedAI(creature) { };

        bool CanBeSeen(Player const* player) override
        {
            // Only visible to druids when enabled
            if (!sSST->IsShapeshiftTransmogEnabled())
                return false;

            return player->getClass() == CLASS_DRUID;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_shapeshift_transmogrifierAI(creature);
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (!sSST->IsShapeshiftTransmogEnabled())
        {
            CloseGossipMenuFor(player);
            return true;
        }

        // Only allow druids
        if (player->getClass() != CLASS_DRUID)
        {
            CloseGossipMenuFor(player);
            return true;
        }

        WorldSession* session = player->GetSession();
        LocaleConstant locale = session->GetSessionDbLocaleIndex();

        // Clear caches
        sSST->pageCache.erase(player->GetGUID());
        sSST->selectedFormCache.erase(player->GetGUID());

        // Add form options
        for (uint8 formType = SSTMOG_TYPE_CAT; formType < SSTMOG_TYPE_MAX; ++formType)
        {
            std::string icon = GetFormIcon((ShapeshiftTransmogFormType)formType);
            std::string text = GetFormText(locale, (ShapeshiftTransmogFormType)formType);

            // Check if there's an active transmog for this form
            uint32 activeDisplay = sSST->GetActiveDisplay(player->GetGUID(), (ShapeshiftTransmogFormType)formType);
            if (activeDisplay > 0)
            {
                auto dispInfo = sSST->GetDisplayInfo(activeDisplay);
                if (dispInfo)
                    text += " " + GetSSTLocaleText(locale, SSTMOG_TEXT_CURRENT) + " " + dispInfo->GetName(locale);
            }

            AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG, icon + text, SSTMOG_SENDER_SELECT_FORM, formType);
        }

        SendGossipMenuFor(player, sSST->NpcText, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();
        WorldSession* session = player->GetSession();
        LocaleConstant locale = session->GetSessionDbLocaleIndex();
        uint32 accountId = session->GetAccountId();

        switch (sender)
        {
            case SSTMOG_SENDER_SELECT_FORM:
            {
                // action = formType
                ShapeshiftTransmogFormType formType = (ShapeshiftTransmogFormType)action;
                sSST->selectedFormCache[player->GetGUID()] = formType;
                sSST->pageCache[player->GetGUID()] = 0;

                ShowDisplaysForForm(player, creature, formType, 0);
                break;
            }
            case SSTMOG_SENDER_SELECT_DISPLAY:
            {
                // action = displayId
                ShapeshiftTransmogFormType formType = (ShapeshiftTransmogFormType)sSST->selectedFormCache[player->GetGUID()];

                if (sSST->SetActiveDisplay(player, formType, action))
                {
                    auto dispInfo = sSST->GetDisplayInfo(action);
                    std::string msg = GetSSTLocaleText(locale, SSTMOG_TEXT_APPLIED);
                    if (dispInfo)
                        msg += " (" + dispInfo->GetName(locale) + ")";
                    session->SendAreaTriggerMessage("{}", msg.c_str());
                }

                // Return to form selection
                ShowDisplaysForForm(player, creature, formType, sSST->pageCache[player->GetGUID()]);
                break;
            }
            case SSTMOG_SENDER_REMOVE:
            {
                // action = formType
                ShapeshiftTransmogFormType formType = (ShapeshiftTransmogFormType)action;

                if (sSST->ClearActiveDisplay(player, formType))
                {
                    session->SendAreaTriggerMessage("{}", GetSSTLocaleText(locale, SSTMOG_TEXT_REMOVED).c_str());

                    // If player is currently in this form, reset to default
                    ShapeshiftForm currentForm = player->GetShapeshiftForm();
                    if (sSST->GetFormTypeFromShapeshiftForm(currentForm) == formType)
                    {
                        // Re-apply the form to reset display and scale
                        uint32 defaultModel = player->GetModelForForm(currentForm, 0);
                        if (defaultModel)
                        {
                            player->SetDisplayId(defaultModel);
                            player->SetObjectScale(1.0f); // Reset to default scale
                        }
                    }
                }

                ShowDisplaysForForm(player, creature, formType, sSST->pageCache[player->GetGUID()]);
                break;
            }
            case SSTMOG_SENDER_PAGE_NEXT:
            {
                ShapeshiftTransmogFormType formType = (ShapeshiftTransmogFormType)sSST->selectedFormCache[player->GetGUID()];
                uint32 page = sSST->pageCache[player->GetGUID()] + 1;
                sSST->pageCache[player->GetGUID()] = page;
                ShowDisplaysForForm(player, creature, formType, page);
                break;
            }
            case SSTMOG_SENDER_PAGE_PREV:
            {
                ShapeshiftTransmogFormType formType = (ShapeshiftTransmogFormType)sSST->selectedFormCache[player->GetGUID()];
                uint32 page = sSST->pageCache[player->GetGUID()];
                if (page > 0)
                    page--;
                sSST->pageCache[player->GetGUID()] = page;
                ShowDisplaysForForm(player, creature, formType, page);
                break;
            }
            case SSTMOG_SENDER_MAIN_MENU:
            default:
                OnGossipHello(player, creature);
                break;
        }

        return true;
    }

private:
    void ShowDisplaysForForm(Player* player, Creature* creature, ShapeshiftTransmogFormType formType, uint32 page)
    {
        WorldSession* session = player->GetSession();
        LocaleConstant locale = session->GetSessionDbLocaleIndex();
        uint32 accountId = session->GetAccountId();

        std::vector<ShapeshiftDisplayInfo const*> displays = sSST->GetUnlockedDisplaysForForm(accountId, formType);
        uint32 totalDisplays = displays.size();
        uint32 itemsPerPage = sSST->ItemsPerPage;

        if (totalDisplays == 0)
        {
            // No unlocks for this form
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, GetSSTLocaleText(locale, SSTMOG_TEXT_NO_UNLOCKS), SSTMOG_SENDER_MAIN_MENU, 0);
        }
        else
        {
            uint32 startIdx = page * itemsPerPage;
            uint32 endIdx = std::min(startIdx + itemsPerPage, totalDisplays);

            // Get current active display for this form
            uint32 activeDisplay = sSST->GetActiveDisplay(player->GetGUID(), formType);

            for (uint32 i = startIdx; i < endIdx; ++i)
            {
                auto dispInfo = displays[i];
                std::string text = dispInfo->GetName(locale);

                // Mark current active
                if (dispInfo->displayId == activeDisplay)
                    text += " " + GetSSTLocaleText(locale, SSTMOG_TEXT_CURRENT);

                AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG, text, SSTMOG_SENDER_SELECT_DISPLAY, dispInfo->displayId);
            }

            // Pagination
            if (page > 0)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, GetSSTLocaleText(locale, SSTMOG_TEXT_PREV_PAGE), SSTMOG_SENDER_PAGE_PREV, 0);
            if (endIdx < totalDisplays)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, GetSSTLocaleText(locale, SSTMOG_TEXT_NEXT_PAGE), SSTMOG_SENDER_PAGE_NEXT, 0);

            // Remove option if there's an active transmog
            if (activeDisplay > 0)
            {
                AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG,
                    "|TInterface/ICONS/INV_Enchant_Disenchant:30:30:-18:0|t" + GetSSTLocaleText(locale, SSTMOG_TEXT_REMOVE),
                    SSTMOG_SENDER_REMOVE, formType);
            }
        }

        // Back button
        AddGossipItemFor(player, GOSSIP_ICON_MONEY_BAG,
            "|TInterface/ICONS/Ability_Spy:30:30:-18:0|t" + GetSSTLocaleText(locale, SSTMOG_TEXT_BACK),
            SSTMOG_SENDER_MAIN_MENU, 0);

        SendGossipMenuFor(player, sSST->NpcText, creature->GetGUID());
    }
};

class PS_ShapeshiftTransmog : public PlayerScript
{
public:
    PS_ShapeshiftTransmog() : PlayerScript("PS_ShapeshiftTransmog", {
        PLAYERHOOK_ON_LOGIN,
        PLAYERHOOK_ON_LOGOUT
    }) { }

    void OnPlayerLogin(Player* player) override
    {
        if (!sSST->IsShapeshiftTransmogEnabled())
            return;

        // Only load for druids
        if (player->getClass() != CLASS_DRUID)
            return;

        sSST->LoadActiveDisplays(player->GetGUID());
    }

    void OnPlayerLogout(Player* player) override
    {
        sSST->UnloadActiveDisplays(player->GetGUID());
    }
};

class US_ShapeshiftTransmog : public UnitScript
{
public:
    US_ShapeshiftTransmog() : UnitScript("US_ShapeshiftTransmog", true, {
        UNITHOOK_ON_AURA_APPLY
    }) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        // Cheapest checks first - most auras are on non-players
        if (!unit->IsPlayer())
            return;

        Player* player = unit->ToPlayer();

        // Only druids have shapeshift transmogs
        if (player->getClass() != CLASS_DRUID)
            return;

        // Check config (rare to be disabled, but cheap check)
        if (!sSST->IsShapeshiftTransmogEnabled())
            return;

        // Now check if player even has any active transmogs (avoid aura inspection if not)
        ShapeshiftForm shapeshiftForm = player->GetShapeshiftForm();
        if (shapeshiftForm == FORM_NONE)
            return;

        auto dispInfo = sSST->GetTransmoggedDisplayInfo(player, shapeshiftForm);
        if (!dispInfo)
            return;

        // Only now do we check if this specific aura is a shapeshift aura
        // SPELL_AURA_MOD_SHAPESHIFT is always in Effect[0]
        if (!aura || !aura->GetSpellInfo())
            return;

        if (aura->GetSpellInfo()->Effects[0].ApplyAuraName != SPELL_AURA_MOD_SHAPESHIFT)
            return;

        // Apply the transmogged display and scale
        player->SetDisplayId(dispInfo->displayId);
        player->SetObjectScale(dispInfo->scale);
    }
};

class WS_ShapeshiftTransmog : public WorldScript
{
public:
    WS_ShapeshiftTransmog() : WorldScript("WS_ShapeshiftTransmog", {
        WORLDHOOK_ON_STARTUP
    }) { }

    void OnStartup() override
    {
        sSST->LoadConfig(false);
        sSST->LoadDisplays();
        sSST->LoadUnlocks();
    }
};

void AddSC_ShapeshiftTransmog()
{
    new npc_shapeshift_transmogrifier();
    new PS_ShapeshiftTransmog();
    new US_ShapeshiftTransmog();
    new WS_ShapeshiftTransmog();
}
