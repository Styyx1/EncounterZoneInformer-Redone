#pragma once

namespace EZI {

	using EventResult = RE::BSEventNotifyControl;

	struct Informer : REX::TSingleton<Informer>, RE::BSTEventSink<RE::BGSActorCellEvent> {

		enum class LevelGapType : uint16_t
		{
			Gap1,
			Gap5,
			Gap10,
			Gap15,
			Gap20
		};

		[[nodiscard]] inline LevelGapType GetLevelGap(std::int32_t playerLevel, std::int32_t zoneLevel)
		{
			const auto diff = zoneLevel - playerLevel;

			if (diff <= 1)
				return LevelGapType::Gap1;
			else if (diff <= 5)
				return LevelGapType::Gap5;
			else if (diff <= 10)
				return LevelGapType::Gap10;
			else if (diff <= 15)
				return LevelGapType::Gap15;
			else
				return LevelGapType::Gap20;
		}

		std::string ReplaceAliases(const std::string& str, const std::string& loc, int lvl);

		virtual EventResult ProcessEvent(const RE::BGSActorCellEvent* a_event, RE::BSTEventSource<RE::BGSActorCellEvent>* a_eventSource);

		static void Register();

		bool IsSafeLocation(RE::TESObjectCELL* cell) const;
		void PrintNotification(const std::string& notif, const std::string& debug_notif, std::string cell_name = "", uint8_t level = 1);
		std::vector<std::string> location_exceptions{
			"LocTypeInn",
			"BYOH_LocTypeHomestead",
			"LocTypePlayerHouse",
			"LoctypeSettlement",
			"LocTypeTown",
			"LocTypeCity",
			"LocTypeFarm",
			"LocTypeStore",
		};

	};
}
