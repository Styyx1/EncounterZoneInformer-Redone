#include "config.h"
#include "encounterzoneinformer.h"

static void InitEZI(SKSE::MessagingInterface::Message* a_msg) {
	switch (a_msg->type) {
	case SKSE::MessagingInterface::kDataLoaded:
		EZI::Informer::Register();
	}
}

SKSE_PLUGIN_LOAD(const SKSE::LoadInterface* a_skse)
{
	SKSE::Init(a_skse);
	EZI::CONFIG::UpdateSettings();
	if (const auto messaging{ SKSE::GetMessagingInterface() }; !messaging->RegisterListener(InitEZI))
		return false;
	return true;
}
