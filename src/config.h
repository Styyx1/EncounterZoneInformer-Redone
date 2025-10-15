#pragma once

namespace Config {
	namespace SettingConstants {
		inline constexpr std::string_view toml_path_default = "Data/SKSE/Plugins/encounter-zones-informer.toml";
		inline constexpr std::string_view toml_path_custom = "Data/SKSE/Plugins/encounter-zones-informer_custom.toml";
	}
	struct Settings : REX::Singleton<Settings>{

		static inline REX::TOML::U32 notification_delay_time{ "General", "uNotificationDelay", (uint32_t)5 };
        static inline REX::TOML::Str levelgap1_notification1{"LevelGap1", "sNotification_debug",(std::string)"<font color='#55ff55'>WARNING:</font> {loc} is a <font color='#55ff55'>level {lvl}</font> zone"};
        static inline REX::TOML::Str levelgap1_notification2{"LevelGap1", "sNotification_default",(std::string)"<font color='#55ff55'>This place doesn't seem too dangerous.</font>"};
        static inline REX::TOML::Str levelgap5_notification1{"LevelGap5", "sNotification_debug",(std::string)"<font color='#ffff55'>WARNING:</font> {loc} is a <font color='#ffff55'>level {lvl}</font> zone"};
        static inline REX::TOML::Str levelgap5_notification2{"LevelGap5", "sNotification_default",(std::string)"<font color='#ffff55'>I should be careful here.</font>"};
        static inline REX::TOML::Str levelgap10_notification1{"LevelGap10", "sNotification_debug",(std::string)"<font color='#ff9955'>WARNING:</font> {loc} is a <font color='#ff9955'>level {lvl}</font> zone"};
        static inline REX::TOML::Str levelgap10_notification2{"LevelGap10", "sNotification_default",(std::string)"<font color='#ff9955'>This place is dangerous.</font>"};
        static inline REX::TOML::Str levelgap15_notification1{"LevelGap15", "sNotification_debug",(std::string)"<font color='#ff5555'>WARNING:</font> {loc} is a <font color='#ff5555'>level {lvl}</font> zone"};
        static inline REX::TOML::Str levelgap15_notification2{"LevelGap15", "sNotification_default",(std::string)"<font color='#ff5555'>Death or Sovngarde!</font>"};
        static inline REX::TOML::Str levelgap20_notification1{"LevelGap20", "sNotification_debug",(std::string)"<font color='#ff5555'>WARNING:</font> {loc} is a <font color='#ff5555'>level {lvl}</font> zone"};
        static inline REX::TOML::Str levelgap20_notification2{"LevelGap20", "sNotification_default",(std::string)"<font color='#ff5555'>Death or Sovngarde!</font>"};
        static inline REX::TOML::Bool debug_logging{ "Log", "Debug", false };

        void Update();
        void SaveSettings();
    };

    inline void Settings::Update()
    {
        auto toml = REX::TOML::SettingStore::GetSingleton();
        toml->Init(SettingConstants::toml_path_default.data(), SettingConstants::toml_path_custom.data());
        toml->Load();

        if (notification_delay_time.GetValue() < 5) {
            notification_delay_time.SetValue(5);
            SaveSettings();
        }
    }

    inline void Settings::SaveSettings()
    {
        auto toml = REX::TOML::SettingStore::GetSingleton();
        toml->Init(SettingConstants::toml_path_default.data(), SettingConstants::toml_path_custom.data());
        toml->Save();
    }
}