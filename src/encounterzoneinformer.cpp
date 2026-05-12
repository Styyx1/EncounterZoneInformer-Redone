#include "encounterzoneinformer.h"
#include "RE/S/SendHUDMessage.h"
#include "config.h"

namespace EZI {
	std::string Informer::ReplaceAliases(const std::string& str, const std::string& loc, int lvl)
	{
		{
			std::string out = str;
			size_t pos = 0;

			while ((pos = out.find("{loc}", pos)) != std::string::npos)
				out.replace(pos, 5, loc);

			pos = 0;
			while ((pos = out.find("{lvl}", pos)) != std::string::npos)
				out.replace(pos, 5, std::to_string(lvl));

			return out;
		}
	}
	EventResult Informer::ProcessEvent(const RE::BGSActorCellEvent* a_event, RE::BSTEventSource<RE::BGSActorCellEvent>* a_eventSource)
	{
		if(!a_event || !a_event->actor || !a_event->actor.get())
			return EventResult::kContinue;

		auto actor = a_event->actor.get().get();
		auto player = RE::PlayerCharacter::GetSingleton();
		if (actor != player) {
			REX::DEBUG("EZI::Informer | Ignored event: actor {:X} is not the player.", actor->GetFormID());
			return EventResult::kContinue;
		}

		auto cellID = a_event->cellID;
		if (!cellID) {
			REX::DEBUG("EZI::Informer | Ignored event: cellID was null or invalid.");
			return EventResult::kContinue;
		}

		auto cell = RE::TESForm::LookupByID<RE::TESObjectCELL>(cellID);
		if (!cell) {
			REX::DEBUG("EZI::Informer | Ignored event: failed to resolve TESObjectCELL from ID {:X}.", cellID);
			return EventResult::kContinue;
		}

		if (a_event->flags.any(RE::BGSActorCellEvent::CellFlag::kLeave))
			return EventResult::kContinue;

		REX::DEBUG("EZI::Informer | Entered cell: '{}' [{:X}]", cell->GetName(), cellID);



		if (IsSafeLocation(cell)) {
			REX::DEBUG("EZI::Informer | Cell '{}' is marked as safe � skipping encounter zone notification.", cell->GetName());
			return EventResult::kContinue;
		}

		auto ez = cell->extraList.GetEncounterZone();
		if (!ez) {
			REX::DEBUG("EZI::Informer | Cell '{}' has no associated EncounterZone.", cell->GetName());
			return EventResult::kContinue;
		}

		REX::DEBUG("EZI::Informer | Found EncounterZone '{}' (FormID: {:X}) | MinLevel: {}, MaxLevel: {}",
			ez->GetFormEditorID(),
			ez->GetFormID(),
			ez->data.minLevel,
			ez->data.maxLevel);

		auto player_level = player->GetLevel();
		auto ez_level = ez->data.minLevel;

		switch (GetLevelGap(player_level, ez_level)) {
		case LevelGapType::Gap1:
			PrintNotification(CONFIG::levelgap1_notification2.GetValue(), CONFIG::levelgap1_notification1.GetValue(), cell->GetName(), ez_level);
			break;
		case LevelGapType::Gap5:
			PrintNotification(CONFIG::levelgap5_notification2.GetValue(), CONFIG::levelgap5_notification1.GetValue(), cell->GetName(), ez_level);
			break;
		case LevelGapType::Gap10:
			PrintNotification(CONFIG::levelgap10_notification2.GetValue(), CONFIG::levelgap10_notification1.GetValue(), cell->GetName(), ez_level);
			break;
		case LevelGapType::Gap15:
			PrintNotification(CONFIG::levelgap15_notification2.GetValue(), CONFIG::levelgap15_notification1.GetValue(), cell->GetName(), ez_level);
			break;
		case LevelGapType::Gap20:
			PrintNotification(CONFIG::levelgap20_notification2.GetValue(), CONFIG::levelgap20_notification1.GetValue(), cell->GetName(), ez_level);
			break;
		default:
			break;

		}	
		return EventResult::kContinue;
	}
	void Informer::Register()
	{
		auto player = RE::PlayerCharacter::GetSingleton();

		if (!player)
			return;
		player->AddEventSink(Informer::GetSingleton());
		REX::INFO("Register for Cell Event");
	}

	bool Informer::IsSafeLocation(RE::TESObjectCELL* cell) const
	{
		if (!cell)
			return false;
		if (cell->HasAnyKeywordByEditorID(location_exceptions))
			return true;

		auto loc = cell->GetLocation();
		if (!loc)
			return false;
		if (loc->HasAnyKeywordByEditorID(location_exceptions))
			return true;

		return false;
	}

	void Informer::PrintNotification(const std::string& notif, const std::string& debug_notif, std::string cell_name, uint8_t level)
	{
		REX::DEBUG("Debug logging is {}", CONFIG::debug_logging.GetValue() ? "enabled" : "disabled");

		const auto debug_enable = CONFIG::debug_logging.GetValue();
		std::jthread([=, this] {
			using namespace std::chrono_literals;
			std::this_thread::sleep_for(std::chrono::seconds(CONFIG::notification_delay_time.GetValue()));
			SKSE::GetTaskInterface()->AddTask([=, this, &debug_enable] {
				if (debug_enable) {
					RE::SendHUDMessage::ShowHUDMessage(ReplaceAliases(debug_notif, cell_name, level).c_str(), nullptr, true);
				}
				RE::SendHUDMessage::ShowHUDMessage(ReplaceAliases(notif, cell_name, level).c_str(), nullptr, true);

				REX::DEBUG("Displayed notifications: '{}' and '{}'", debug_notif, notif);

				});
			}).detach();
	}
}


