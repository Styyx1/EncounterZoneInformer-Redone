#pragma once


namespace EZI{
    namespace CONFIG{
        		static inline REX::TOML::U32 notification_delay_time{ "General", "uNotificationDelay", (uint32_t)5 };
        inline REX::TOML::Str levelgap1_notification1{"LevelGap1", "sNotification_debug",(std::string)"<font color='#55ff55'>WARNING:</font> {loc} is a <font color='#55ff55'>level {lvl}</font> zone"};
        inline REX::TOML::Str levelgap1_notification2{"LevelGap1", "sNotification_default",(std::string)"<font color='#55ff55'>This place doesn't seem too dangerous.</font>"};
        inline REX::TOML::Str levelgap5_notification1{"LevelGap5", "sNotification_debug",(std::string)"<font color='#ffff55'>WARNING:</font> {loc} is a <font color='#ffff55'>level {lvl}</font> zone"};
        inline REX::TOML::Str levelgap5_notification2{"LevelGap5", "sNotification_default",(std::string)"<font color='#ffff55'>I should be careful here.</font>"};
        inline REX::TOML::Str levelgap10_notification1{"LevelGap10", "sNotification_debug",(std::string)"<font color='#ff9955'>WARNING:</font> {loc} is a <font color='#ff9955'>level {lvl}</font> zone"};
        inline REX::TOML::Str levelgap10_notification2{"LevelGap10", "sNotification_default",(std::string)"<font color='#ff9955'>This place is dangerous.</font>"};
        inline REX::TOML::Str levelgap15_notification1{"LevelGap15", "sNotification_debug",(std::string)"<font color='#ff5555'>WARNING:</font> {loc} is a <font color='#ff5555'>level {lvl}</font> zone"};
        inline REX::TOML::Str levelgap15_notification2{"LevelGap15", "sNotification_default",(std::string)"<font color='#ff5555'>Death or Sovngarde!</font>"};
        inline REX::TOML::Str levelgap20_notification1{"LevelGap20", "sNotification_debug",(std::string)"<font color='#ff5555'>WARNING:</font> {loc} is a <font color='#ff5555'>level {lvl}</font> zone"};
        inline REX::TOML::Str levelgap20_notification2{"LevelGap20", "sNotification_default",(std::string)"<font color='#ff5555'>Death or Sovngarde!</font>"};
        inline REX::TOML::Bool debug_logging{ "Log", "Debug", false };

        void UpdateSettings(bool a_save = false);
        

    }

    inline void CONFIG::UpdateSettings(const bool a_save){
        const auto toml = REX::FTomlSettingStore::GetSingleton();
        toml->Init("Data/SKSE/Plugins/encounter-zones-informer.toml", "Data/SKSE/Plugins/encounter-zones-informer_custom.toml");
        if(!a_save)
            toml->Load();
        else 
            toml->Save();
    }
}