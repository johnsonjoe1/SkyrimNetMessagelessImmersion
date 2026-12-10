#include "DumpThoughts.h"
#include "handle_active_magic_effect_changes.h"
#include "handle_arousal.h"
#include "handle_config_ini_file.h"
#include "handle_iNeed.h"
#include "handle_player_dirt.h"
#include "handle_yps.h"
#include "misc.h"
#include "RE/S/SendHUDMessage.h"
#include <optional>

namespace
{
	std::optional<std::chrono::steady_clock::time_point> lastYpsHeelsWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastBimboCorruptionWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastArousalWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastAproposOralWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastAproposVaginalWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastAproposAnalWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastDirtWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastFatigueWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastHungerWhiningTimestamp;
	std::optional<std::chrono::steady_clock::time_point> lastThirstWhiningTimestamp;

	void complain_about_apropos_wear(RE::PlayerCharacter* player, std::chrono::seconds oralCooldown,
		std::chrono::seconds vaginalCooldown, std::chrono::seconds analCooldown)
	{
		auto* dataHandler = RE::TESDataHandler::GetSingleton();
		const auto* apropos = dataHandler ? dataHandler->LookupModByName("Apropos2.esp") : nullptr;
		auto* target = player->GetMagicTarget();
		if (!apropos || !target) {
			return;
		}

		// Apropos2 applies these spells when the current wear stage has gameplay penalties.
		class WearEffectVisitor : public RE::MagicTarget::ForEachActiveEffectVisitor
		{
		public:
			explicit WearEffectVisitor(const RE::TESFile* file) : apropos(file) {}

			RE::BSContainer::ForEachResult Accept(RE::ActiveEffect* effect) override
			{
				if (!effect || !effect->spell || effect->spell->GetFile(0) != apropos ||
					effect->flags.any(RE::ActiveEffect::Flag::kInactive, RE::ActiveEffect::Flag::kDispelled)) {
					return RE::BSContainer::ForEachResult::kContinue;
				}

				switch (effect->spell->GetLocalFormID()) {
				case 0xAA11:  // Vaginal stamina regeneration
					vaginalStaminaRegeneration = true;
					vaginalPain = true;
					break;
				case 0xAA13:  // Vaginal movement speed
					vaginalMovementSpeed = true;
					vaginalPain = true;
					break;
				case 0xAA15:  // Vaginal health regeneration
					vaginalHealthRegeneration = true;
					vaginalPain = true;
					break;
				case 0xAA0B:  // Anal health regeneration
					analHealthRegeneration = true;
					analPain = true;
					break;				
				case 0xAA0D:  // Anal movement speed
					analMovementSpeed = true;
					analPain = true;
					break;				
				case 0xAA1B:  // Anal stamina regeneration
					analStaminaRegeneration = true;
					analPain = true;
					break;
				case 0xAA17:  // Oral speech
					oralSpeech = true;
					oralPain = true;
					break;				
				case 0xAA19:  // Oral magicka regeneration
					oralMagickaRegeneration = true;
					oralPain = true;
					break;
				}
				return RE::BSContainer::ForEachResult::kContinue;
			}

			const RE::TESFile* apropos;
			bool vaginalPain = false;
			bool vaginalStaminaRegeneration = false;
			bool vaginalHealthRegeneration = false;
			bool vaginalMovementSpeed = false;

			bool analPain = false;
			bool analStaminaRegeneration = false;
			bool analHealthRegeneration = false;
			bool analMovementSpeed = false;

			bool oralPain = false;
			bool oralSpeech = false;
			bool oralMagickaRegeneration = false;
		};

		WearEffectVisitor wear(apropos);
		target->VisitEffects(wear);
		if (wear.vaginalPain &&
			(!lastAproposVaginalWhiningTimestamp || std::chrono::steady_clock::now() - *lastAproposVaginalWhiningTimestamp >= vaginalCooldown)) {
				std::string vaginalComplaint = "Your pussy still hurts from being fucked hard. The pain is taking a toll on you. ";
				if (wear.vaginalMovementSpeed) {
					vaginalComplaint += "In particular your movement speed is affected, because you cannot walk so fast with your pussy in pain. ";
				}
				if (wear.vaginalHealthRegeneration) {
					vaginalComplaint += "In particular your health regeneration is also affected, making recovery slower because of the injury in your pussy. ";
				}
				if (wear.vaginalStaminaRegeneration) {
					vaginalComplaint += "And also your stamina regeneration is affected, making spellcasting harder because of the pussy pain. ";
				}	
				vaginalComplaint += "In your own words, complain about the lingering pain and make it absolutely clear that you are speaking about soreness in your pussy, because the player wouldn't know what you are referring to.  Maybe even hint at the reasons what caused it.";
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				vaginalComplaint.c_str());
			lastAproposVaginalWhiningTimestamp = std::chrono::steady_clock::now();
		}
		if (wear.analPain &&
			(!lastAproposAnalWhiningTimestamp || std::chrono::steady_clock::now() - *lastAproposAnalWhiningTimestamp >= analCooldown)) {
				std::string analComplaint = "Your ass still hurts from being fucked in the ass hard. The pain is taking a toll on you. ";
				if (wear.analMovementSpeed) {
					analComplaint += "In particular your movement speed is affected, because you cannot walk so fast with your ass in pain. ";
				}
				if (wear.analHealthRegeneration) {
					analComplaint += "In particular your health regeneration is also affected, making recovery slower because of the injury in your ass. ";
				}
				if (wear.analStaminaRegeneration) {
					analComplaint += "And also your stamina regeneration is affected, making spellcasting harder because of the ass pain. ";
				}
				analComplaint += "In your own words, complain about the lingering pain and make it absolutely clear that you are speaking about soreness in your ass, because the player wouldn't know what you are referring to.  Maybe even hint at the reasons what caused it.";
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				analComplaint.c_str());
			lastAproposAnalWhiningTimestamp = std::chrono::steady_clock::now();
		}
		if (wear.oralPain &&
			(!lastAproposOralWhiningTimestamp || std::chrono::steady_clock::now() - *lastAproposOralWhiningTimestamp >= oralCooldown)) {
				std::string oralComplaint = "Your mouth still hurts from being mouth-fucked and made to give blowjobs. The pain is taking a toll on you. ";
				if (wear.oralSpeech) {
					oralComplaint += "In particular your speech is affected, making it harder to talk because of the mouth pain. ";
				}
				if (wear.oralMagickaRegeneration) {
					oralComplaint += "In particular your Magicka regeneration is also affected, making spellcasting harder because of the injury in your mouth. ";
				}
				oralComplaint += "In your own words, complain about the lingering pain and make it absolutely clear that you are speaking about soreness in your mouth from getting fucked in the mouth, because the player wouldn't know what you are referring to.  Maybe even hint at the reasons what caused it.";
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				oralComplaint.c_str());
			lastAproposOralWhiningTimestamp = std::chrono::steady_clock::now();
		}
	}
}

void run_constant_whining_in_case_of_silence()
{
	const auto& settings = SNMI::GetSettings();
	if (!settings.enableConstantWhining) {
		return;
	}
	auto* player = RE::PlayerCharacter::GetSingleton();
	if (!player) {
		return;
	}
	const auto requiredSilence = std::string_view(player->GetName()) == "Lillith" ? 20 : settings.silenceRequiredBeforeSpontaneousStatusWhining;
	const auto silenceDuration = std::chrono::steady_clock::now() - DumpThoughts::GetLastSpeechTimestamp();

	if (silenceDuration >= std::chrono::seconds(requiredSilence)) {
		// LillithOnlyBox(std::format("run_constant_whining_in_case_of_silence() ran after at least {} seconds without a thought.", requiredSilence));
		// LillithOnlyHUDmessage(std::format("run_constant_whining_...() ran ({} sec no thought).", requiredSilence));

		if (settings.enableConstantWhiningAboutFatigue && handle_iNeed::previous_iNeed_fatigue_level == 3 &&
			(!lastFatigueWhiningTimestamp || std::chrono::steady_clock::now() - *lastFatigueWhiningTimestamp >=
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutFatigue))) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				"You are extremely tired. You need a good long night of sleep. Your base Stamina and Magicka are reduced by about 55%. Your movement speed is reduced by 15%. And you can learn new skills 70% slower. Say so in your response and make clear that you are speaking about your fatigue from sleep deprivation.  But don't mention any exact numbers in your response.");
			lastFatigueWhiningTimestamp = std::chrono::steady_clock::now();
		}
		if (settings.enableConstantWhiningAboutHunger && handle_iNeed::previous_iNeed_hunger_level == 3 &&
			(!lastHungerWhiningTimestamp || std::chrono::steady_clock::now() - *lastHungerWhiningTimestamp >=
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutHunger))) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				"You are extremely hungry. You need to eat a substantial meal to regain your strength. Your base Health regeneration and damage output are reduced by 70%. And sleeping is less effective by about 20%. Say so in your response and make clear that you are speaking about your hunger.  But don't mention any exact numbers in your response.");
			lastHungerWhiningTimestamp = std::chrono::steady_clock::now();
		}
		if (settings.enableConstantWhiningAboutThirst && handle_iNeed::previous_iNeed_thirst_level == 3 &&
			(!lastThirstWhiningTimestamp || std::chrono::steady_clock::now() - *lastThirstWhiningTimestamp >=
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutThirst))) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				"You are extremely thirsty. You need to drink a substantial amount of water to stay hydrated. Your base Stamina and Magicka regeneration are reduced by about 70%. And sleeping is less effective by about 20%. And also you need 70% more time in between shouts from your dry throat. Say so in your response and make clear that you are speaking about your thirst.  But don't mention any exact numbers in your response.");
			lastThirstWhiningTimestamp = std::chrono::steady_clock::now();
		}
		if (settings.enableConstantWhiningAboutDirt &&
			(!lastDirtWhiningTimestamp || std::chrono::steady_clock::now() - *lastDirtWhiningTimestamp >=
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutDirt)) &&
			handle_player_dirt::is_player_almost_at_filthy_dirt_stage()) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				"You are very dirty. You need a proper bath with soap to get clean again. Your speechcraft effectiveness is reduced by 50%, because other people find you disgusting. And also your sneak ability is reduced by 25, because adversaries can smell you. And also your disease resistance is reduced by 100%, because you are more susceptible to infections. Say so in your response and make clear that you are speaking about your dirtiness.  But don't mention any exact numbers in your response.");
			lastDirtWhiningTimestamp = std::chrono::steady_clock::now();
		}
		if (settings.enableConstantWhiningAboutSickness && get_current_ataxia_stage() == AtaxiaStage::stage2) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(
				"You are suffering from the most severe stage of Ataxia. The disease is making you move more slowly and deal less damage to enemies. Say so in your response and make clear that these symptoms are caused by your severe Ataxia.");
		}
		if (settings.enableConstantWhiningAboutArousal &&
			(!lastArousalWhiningTimestamp || std::chrono::steady_clock::now() - *lastArousalWhiningTimestamp >=
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutArousal))) {
			if (const auto arousalThought = handle_arousal::get_current_high_arousal_thought(); !arousalThought.empty()) {
				DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(arousalThought);
				lastArousalWhiningTimestamp = std::chrono::steady_clock::now();
			}
		}
		if (auto* dataHandler = RE::TESDataHandler::GetSingleton()) {

			if (settings.enableConstantWhiningAboutBimboCorruption &&
				(!lastBimboCorruptionWhiningTimestamp || std::chrono::steady_clock::now() - *lastBimboCorruptionWhiningTimestamp >=
					std::chrono::seconds(settings.cooldownForConstantWhiningAboutBimboCorruption))) {

				// BoS's CC_SexEventsScript.CC_PlayerBimboLevel property is bound to CC_PlayerBimboScore.
				auto* corruption = dataHandler->LookupForm<RE::TESGlobal>(0x33192B, "CustomComments.esp");
				auto* suppressed = dataHandler->LookupForm<RE::TESGlobal>(0x4CBC91, "CustomComments.esp");  // CC_IsPlayerBimboSuppressed
				// BoS labels corruption above 60 as High, above 80 as Very High, and 100+ as Gone Too Far.
				// suppression is only relevant, after you've become a bimbo
				// && suppressed && suppressed->value == 0.0f
				if (corruption && corruption->value > 80.0f && corruption->value < 99.0f ) {
					DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(std::format(
						"Your current bimbo corruption level is {:.0f}, which is high or worse, because at 100 you will permanently become a bimbo. Speak in character, like a brainless bimbo, and let the player know how the bimbo corruption makes your mind foggy and unable to focus on anything but fashion and pleasure.  Your thoughts should make is somewhat clear, that you are speaking about very high bimbo corruption levels of your mind.",
						corruption->value));
					lastBimboCorruptionWhiningTimestamp = std::chrono::steady_clock::now();
				} else if (corruption) {
					// LillithOnlyBox(std::format(
					// 	"Your current bimbo corruption level is {:.0f}, which is not high enough to trigger the high corruption response.",
					// 	corruption->value));
				}
			}
		}
		if (settings.enableConstantWhiningAboutSickness) {
			for (const auto& sicknessThought : get_current_other_sickness_thoughts()) {
				DumpThoughts::throw_out_IMPORTANT_TTS_thought_with_LILLITH_DEBUG_WINDOW(sicknessThought);
			}
		}
		if (settings.enableConstantWhiningAboutApropos) {
			complain_about_apropos_wear(player,
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutAproposOral),
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutAproposVaginal),
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutAproposAnal));
		}
		if (settings.enableConstantWhiningAboutYpsHeels && actually_wearing_heels_according_to_yps_thoughts &&
			(!lastYpsHeelsWhiningTimestamp || std::chrono::steady_clock::now() - *lastYpsHeelsWhiningTimestamp >=
				std::chrono::seconds(settings.cooldownForConstantWhiningAboutYpsHeels))) {
			const char* heelsThought = nullptr;
			switch (handle_yps::get_current_heels_training_status()) {
			case YpsHeelTrainingStatus::untrained_feet:
				heelsThought = "YOU, the player character, are currently wearing high heels. You are totally untrained with high heels. You are not even a High Heels Novice yet. So they slow you down massively now. It will not be long before your feet start adapting to them and you get the hang of them and can move a bit faster in them. Say as much in your response.";
				break;
			case YpsHeelTrainingStatus::high_heel_novice:
				heelsThought = "YOU, the player character, are currently wearing high heels. You already have some experience with them, but you are still a High Heels Novice, so they still slow you down a bit. It will take maybe another day or two until you get the hang of them and can move a bit faster in them. Say as much in your response.";
				break;
			case YpsHeelTrainingStatus::flexible_feet:
				heelsThought = "YOU, the player character, have been wearing high heels quite a while now. Your feet are now bent to the shape of the heels. That means you are just as clumsy without the heels now as you are with the heels. You might just as well continue your high heels training, so that you will be able to move faster again once your feet reach an even more permanently arched state. Say as much in your response.";
				break;
			case YpsHeelTrainingStatus::high_heel_walker:
				heelsThought = "YOU, the player character, have been wearing high heels quite a while now. Your feet are now bent to the shape of the heels, more than they are adapted to flat shoes. That means you are now more clumsy without the heels than you are with the heels. You need to continue walking in high heels, because this is a bit faster now, and going without high heels will just slow you down. When you train your feet even more with high heels, you will be faster still. Say as much in your response.";
				break;
			case YpsHeelTrainingStatus::arched_feet:
				heelsThought = "YOU, the player character, have trained in high heels so extensively that your feet have become permanently arched. Walking without heels now feels awkward and difficult because your feet are more comfortable in a raised position. Describe how this physical change and dependence on high heels makes you feel. Be sure to mention your arched feet explicitly so the reason for the thought is clear.";
				break;
			case YpsHeelTrainingStatus::bondage_feet:
				heelsThought = "YOU, the player character, have completed your high heel training and your feet have become extremely and permanently arched. Walking barefoot or in ordinary high heels is now difficult; only very steep bondage boots properly support the shape of your feet. Describe how this severe physical change and dependence on bondage boots makes you feel. Be sure to mention your bondage feet explicitly so the reason for the thought is clear.";
				break;
			case YpsHeelTrainingStatus::unknown:
				break;
			}

			if (heelsThought) {
				DumpThoughts::throw_out_IMPORTANT_TTS_thought_message(heelsThought);
				lastYpsHeelsWhiningTimestamp = std::chrono::steady_clock::now();
			}
		}
	}
}
