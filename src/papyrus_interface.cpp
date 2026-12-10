#include "log.h"
#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
#include "DumpThoughts.h"
#include "handle_AND_modesty.h"
#include "handle_config_ini_file.h"
#include "misc.h"
#include <unordered_set>
#include "papyrus_interface.h"
#include "handle_dev_curses.h"

namespace logger = SKSE::log;

std::string previous_milk_string = "No milk string HISTORY defined yet!";

void SNMIPapyrus::reset_game_session_state()
{
	_milkLevel = previous_milk_level = 0.0f;
	_milkMax = previous_milk_max_level = 0.0f;
	_lactacidLevel = previous_lactacid_level = 0.0f;
	_lactacidMax = previous_lactacid_max_level = 0.0f;
	_maidLevel = 0.0f;
	previous_maid_level = -1.0f;
	_milkString.clear();
	previous_milk_string.clear();
	_keepaliveLevel = 0.0f;
	_yps_AddictionLevel = _yps_AddictionBuff = _yps_HeelsWorn = 0.0f;
	previous_yps_AddictionLevel = previous_yps_AddictionBuff = -99.0f;
	previous_yps_HeelsWorn = -1.0f;
	yps_AddictionLevelChangeSinceLastBuff = 0;
	_yps_condition_string.clear();
	_Apropos2Vstate = previous_Apropos2Vstate = 0.0f;
	_Apropos2Astate = previous_Apropos2Astate = 0.0f;
	_Apropos2Ostate = previous_Apropos2Ostate = 0.0f;
	suppress_next_Apropos2_state_updates();
	_lovesickness_flag = previous_lovesickness_flag = 0.0f;
	_lovesickness_euphoria = 0.0f;
	_suppress_next_milk_level_update = true;
	_suppress_next_lactacid_level_update = true;
	_suppress_next_milk_string_update = true;
	_suppress_next_lovesickness_flag_update = true;
	SKSE::log::info("Reset Papyrus bridge state; first updates will establish baselines without change thoughts.");
}

/*
float SNMIPapyrus::previous_milk_level = 0;
float SNMIPapyrus::previous_lactacid_level = 1000000;  // simply don't speak of an increase at game start (given no saved values from previous save)
float SNMIPapyrus::previous_lactacid_max_level = 1000000;  // simply don't speak of an increase at game start (given no saved values from previous save)
float SNMIPapyrus::previous_milk_max_level = 1000000;  // simply don't speak of an increase at game start (given no saved values from previous save)
float SNMIPapyrus::previous_maid_level = -1.0f; 

*/
// FIRST WE INSERT THE PAPYRUS INTERACTION, because this will be triggered by papyrus and we later query the values from here, so the definition must come first.

void SNMIPapyrus::set_lovesickness_flag(RE::StaticFunctionTag*, float a_value)
{
    _lovesickness_flag = a_value;
	if (_suppress_next_lovesickness_flag_update) {
		_suppress_next_lovesickness_flag_update = false;
		previous_lovesickness_flag = a_value;
		return;
	}
	SKSE::log::info("Note:  Lovesickness_flag:  {}  previous_lovesickness_flag: {}", _lovesickness_flag, previous_lovesickness_flag);	
	if ( (_lovesickness_flag > previous_lovesickness_flag ) ) {
		SKSE::log::info("Note: >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> LOVESICKNESS-STATEMENT TRIGGERED !!!!!!!!!!!!!!!!!!!!");	
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("The sex was so great, you are filled with euphoria.  But something else is the matter:  You think you might be falling in love right now.  Say so and let us know how you feel about that!  And make it clear that you speak about your imminent lovesickness in your response!");
		SKSE::log::info("Note:  Milk-level-update thought 3 was delivered.");
	}  else {
		SKSE::log::info("Note: No increase in values, so no LOVESICKNESS-STATEMENT triggerd.");	
	}
	previous_lovesickness_flag = a_value;  // update the previous level for the next check	
}
void SNMIPapyrus::set_lovesickness_euphoria(RE::StaticFunctionTag*, float a_value)
{
    _lovesickness_euphoria = a_value;
}


void SNMIPapyrus::SetMilkLevel(RE::StaticFunctionTag*, float a_value)
{
    _milkLevel = a_value;
	if (_suppress_next_milk_level_update) {
		_suppress_next_milk_level_update = false;
		previous_milk_level = a_value;
		return;
	}
	// float milk_max = 4.0;
	float milk_max = SNMIPapyrus::GetMilkMax();
	if (milk_max == 0) {
		milk_max = 4.0f;  // avoid division by zero, and put in default starting MME user level, only for this function locally
	}

	// maybe the mod isn't even installed.  in that case the level and previous level would be 0 and nothing needs to be done
	if (_milkLevel == 0 && previous_milk_level == 0) {
		return;
	}

    SKSE::log::info("Note:  Milk level updated VIA PUSH FROM PAPYRUS: {}", a_value);
	// So let's do some additional checks here:  If the level just went above 50% of max, this is worthy of a special thought.
	if ( (previous_milk_level > 0.15 ) && (a_value <= 0.15) ) {
		if (SNMI::GetSettings().enableMilkThoughts) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Your breasts are now sucked dry and have no more milk!  Say so and let us know how that makes you feel!  And make it clear that you speak about the milk inside of your breasts in your response!");
			SKSE::log::info("Note:  Milk-level-update thought 1 was delivered.");
		} else {
			SKSE::log::info("Note:  Milk-level-update thought 1 was not delivered because EnableMilkThoughts is disabled.");
		}
	}
	if ( (previous_milk_level < 0.5f * milk_max) &&  (previous_milk_level > 0.01f ) && (a_value >= 0.5f * milk_max) ) {
		if (SNMI::GetSettings().enableMilkThoughts) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Your breasts are filling with milk and have just reached half of their capacity, so you may soon require to be milked!  Say so and let us know what you are thinking!  And make it clear that you speak about the milk inside of your breasts in your response!");
			SKSE::log::info("Note:  Milk-level-update thought 2 was delivered.");
		} else {
			SKSE::log::info("Note:  Milk-level-update thought 2 was not delivered because EnableMilkThoughts is disabled.");
		}
	}
	if ( (previous_milk_level < milk_max) && (a_value >= milk_max) ) {
		if (SNMI::GetSettings().enableMilkThoughts) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Your breasts are filling with milk and have just reached their maximum capacity.  So your breasts need to be milked in order to relieve the pressure in your breasts.  Your breasts need to be milked.  You need to be milked.  Otherwise the milk might start to leak from your breasts at any time now.  Let us know how you feel about that!  And make it clear that you speak about the milk inside of your breasts in your response!");
			SKSE::log::info("Note:  Milk-level-update thought 3 was delivered.");
		} else {
			SKSE::log::info("Note:  Milk-level-update thought 3 was not delivered because EnableMilkThoughts is disabled.");
		}
	}	
	previous_milk_level = a_value;  // update the previous level for the next check
}

void SNMIPapyrus::SetMaidLevel(RE::StaticFunctionTag*, float a_value)
{
    _maidLevel = a_value;

	// maybe the mod isn't even installed.  in that case the level and previous level would be 0 and nothing needs to be done
	if (_maidLevel == 0 && previous_maid_level == 0) {
		return;
	}
	if (previous_maid_level == -1.0f) {  // This is the initial value, so we just set it without any checks, to avoid any weird messages at game start.
		previous_maid_level = _maidLevel;
		return;
	}	

    SKSE::log::info("Note:  Maid level updated VIA PUSH FROM PAPYRUS: {}", a_value);
	// So let's do some additional checks here:  If the level just went above 50% of max, this is worthy of a special thought.
	if ( (previous_maid_level < _maidLevel) ) {
		if (SNMI::GetSettings().enableMilkThoughts) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Your breasts have suddenly gained capacity and advanced to a new milk level!  Say so and let us know how that makes you feel!  And make it clear that you speak about the milk capacity of your breasts and that you might resembe a 'better milk maid' now in your response!");
			SKSE::log::info("Note:  Maid-level-update thought was delivered.");
		} else {
			SKSE::log::info("Note:  Maid-level-update thought was not delivered because EnableMilkThoughts is disabled.");
		}
	}
	previous_maid_level = _maidLevel;  // update the previous level for the next check
}

void SNMIPapyrus::set_yps_AddictionLevel(RE::StaticFunctionTag*, float a_value)
{
    _yps_AddictionLevel = a_value;

	// maybe the mod isn't even installed.  in that case the level and previous level would be 0 and nothing needs to be done
	if (_yps_AddictionLevel == 0 && previous_yps_AddictionLevel == 0) {
		yps_AddictionLevelChangeSinceLastBuff = 0;
		return;
	}
	if (previous_yps_AddictionLevel == -99.0f) {  // This is the initial value, so we just set it without any checks, to avoid any weird messages at game start.
		previous_yps_AddictionLevel = _yps_AddictionLevel;
		yps_AddictionLevelChangeSinceLastBuff = 0;
		return;
	}	

    SKSE::log::info("Note:  yps_AddictionLevel updated VIA PUSH FROM PAPYRUS: {}", a_value);
	yps_AddictionLevelChangeSinceLastBuff = (_yps_AddictionLevel > previous_yps_AddictionLevel) - (_yps_AddictionLevel < previous_yps_AddictionLevel);
	if (yps_AddictionLevelChangeSinceLastBuff != 0) {
		LillithOnlyBox(std::format("YPS state change detected: yps_AddictionLevel ({} -> {})", previous_yps_AddictionLevel, _yps_AddictionLevel));
	}
	previous_yps_AddictionLevel = _yps_AddictionLevel;  // update the previous level for the next check
}
void SNMIPapyrus::set_yps_AddictionBuff(RE::StaticFunctionTag*, float a_value)
{
    _yps_AddictionBuff = a_value;

	// maybe the mod isn't even installed.  in that case the level and previous level would be 0 and nothing needs to be done
	if (_yps_AddictionBuff == 0 && previous_yps_AddictionBuff == 0) {
		yps_AddictionLevelChangeSinceLastBuff = 0;
		return;
	}
	if (previous_yps_AddictionBuff == -99.0f) {  // This is impossible prior value indicates, that there was no update yet.
		previous_yps_AddictionBuff = _yps_AddictionBuff;
		yps_AddictionLevelChangeSinceLastBuff = 0;
		return;
	}	

    SKSE::log::info("Note:  yps_AddicitonBuff updated VIA PUSH FROM PAPYRUS: {}", a_value);
	std::string final_thought_string;
	if ( (previous_yps_AddictionBuff < _yps_AddictionBuff) ) {
		if (yps_AddictionLevelChangeSinceLastBuff < 0) {
			final_thought_string = "YOU, the player character, have become a little less dependent on fashion than before, so your current styling feels more satisfying again. Reflect on this easing of your fashion addiction and how it changes the way you feel about your appearance. Be sure to mention your fashion addiction explicitly so the reason for the thought is clear.";
		} else {
			final_thought_string = "YOU, the player character, feel better styled and more fashionable than before. Notice the renewed satisfaction and confidence your current appearance gives you, and describe how it makes you feel. Be sure to mention your improved styling explicitly so the reason for the thought is clear.";
		}
	}
	if ( (previous_yps_AddictionBuff > _yps_AddictionBuff) ) {
		if (yps_AddictionLevelChangeSinceLastBuff > 0) {
			final_thought_string = "YOU, the player character, are getting so used to being styled well that it no longer gives you quite the same thrill as before. Your fashion addiction and expectations have increased even though your current styling has not necessarily become worse. Reflect on this growing tolerance and whether you need to take your fashion further to feel that good again. Be sure to mention your increasing fashion addiction explicitly so the reason for the thought is clear.";
		} else if (_yps_AddictionBuff <= 0) {
			final_thought_string = "YOU, the player character, are not styled nearly as well as you have become accustomed to. Feeling this underdressed is horrible, and you urgently want to get yourself back into style. Describe what feels missing from your appearance and how strongly you want to correct it. Be sure to mention feeling underdressed explicitly so the reason for the thought is clear.";
		} else {
			final_thought_string = "YOU, the player character, do not feel quite as stylish as you did before. Something about your appearance is now less satisfying, even though you are still reasonably well put together. Reflect on what may be missing and how you might restore your previous sense of style. Be sure to mention your reduced satisfaction with your styling explicitly so the reason for the thought is clear.";
		}
	}
	if (previous_yps_AddictionBuff == _yps_AddictionBuff && yps_AddictionLevelChangeSinceLastBuff > 0) {
		final_thought_string = "YOU, the player character, have become more accustomed to being fashionable, and your expectations about your appearance have risen. Reflect on your growing fashion addiction and whether maintaining or improving your styling is becoming more important to you. Be sure to mention your increasing fashion addiction explicitly so the reason for the thought is clear.";
	}
	if (previous_yps_AddictionBuff == _yps_AddictionBuff && yps_AddictionLevelChangeSinceLastBuff < 0) {
		final_thought_string = "YOU, the player character, have become a little less dependent on fashion than before. Reflect on this easing of your fashion addiction and how it changes the importance you place on being perfectly styled. Be sure to mention your decreasing fashion addiction explicitly so the reason for the thought is clear.";
	}
	if (!final_thought_string.empty()) {
		if (!player_is_in_ANY_SL_scene() && !player_is_in_BATTLEFUCK_scene()) {
			LillithOnlyBox(std::format("YPS state change detected: yps_AddictionBuff ({} -> {}) so we generate the following thought BUT WITH A SILENCE-BASED DELAY: {}", previous_yps_AddictionBuff, _yps_AddictionBuff, final_thought_string));
			DumpThoughts::throw_out_TTS_thought_message_after_silence(final_thought_string, 19);  // throw out this thought as soon as 19 seconds of silence have occured
			SKSE::log::info("Note: Cause-aware YPS addiction thought was delivered.");
		} else {
			LillithOnlyBox(std::format("YPS state change detected while in SL or BattleFuck scene, so the following thought was SUPPRESSED: {}", final_thought_string));
		}
	}
	previous_yps_AddictionBuff = _yps_AddictionBuff;  // update the previous level for the next check
	yps_AddictionLevelChangeSinceLastBuff = 0;
}

void SNMIPapyrus::set_yps_HeelsWorn(RE::StaticFunctionTag*, float a_value)
{
    _yps_HeelsWorn = a_value;

	return;

	// maybe the mod isn't even installed.  in that case the level and previous level would be 0 and nothing needs to be done
	if (_yps_HeelsWorn == 0 && previous_yps_HeelsWorn == 0) {
		return;
	}
	if (previous_yps_HeelsWorn == -1.0f) {  // This is the initial value, so we just set it without any checks, to avoid any weird messages at game start.
		previous_yps_HeelsWorn = _yps_HeelsWorn;
		return;
	}	

    SKSE::log::info("Note:  yps_HeelsWorn updated VIA PUSH FROM PAPYRUS: {}", a_value);
	// So let's do some additional checks here:  If the level just went above 50% of max, this is worthy of a special thought.
	if ( (previous_yps_HeelsWorn < _yps_HeelsWorn) ) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Due to some change in your fashion or in your styling, you now appear even more radiant (or less disgusting) and people will respond more favorable to you this way!  Say as much in your thoughts, and let us know how that makes you feel, given that you like fasion and styling!");
		SKSE::log::info("Note:  yps_HeelsWorn-update thought was delivered.");
	}
	if ( (previous_yps_HeelsWorn > _yps_HeelsWorn) ) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Due to some change in your fashion or in your styling, you now appear even LESS radiant (or even more disgusting) and people will respond less favorable to you this way!  Say as much in your thoughts, and let us know how that makes you feel, given that you like fasion and styling!");
		SKSE::log::info("Note:  yps_HeelsWorn-update thought was delivered.");
	}
	previous_yps_HeelsWorn = _yps_HeelsWorn;  // update the previous level for the next check
}
/*
SNMI_Native.set_yps_Apropos2Vstate(ap.VaginalWearTearState)
SNMI_Native.set_yps_Apropos2Astate(ap.AnalWearTearState)
SNMI_Native.set_yps_Apropos2Ostate(ap.OralWearTearState)
*/

void SNMIPapyrus::suppress_next_Apropos2_state_updates()
{
	_suppress_next_Apropos2Vstate_update = true;
	_suppress_next_Apropos2Astate_update = true;
	_suppress_next_Apropos2Ostate_update = true;
}

void SNMIPapyrus::set_Apropos2Vstate(RE::StaticFunctionTag*, float a_value)
{
	if (_suppress_next_Apropos2Vstate_update) {
		_suppress_next_Apropos2Vstate_update = false;
		previous_Apropos2Vstate = a_value;
		_Apropos2Vstate = a_value;
		return;
	}
	const bool enableAproposThoughts = SNMI::GetSettings().enableAproposThoughts;
	if (enableAproposThoughts && a_value > _Apropos2Vstate) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_with_LILLITH_DEBUG_WINDOW("The sexual encounter that just happened has left you with more pain in your pussy.  Express that pain and make clear that in your response, that this pain in your pussy was caused by too rough fucking!");
	}
	if (enableAproposThoughts && a_value < _Apropos2Vstate) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_with_LILLITH_DEBUG_WINDOW("Your pussy is healing and the pain has eased.  Express your relief about the reduced pain in your response and make it clear that you pussy has healed a bit and also that the vaginal pain from previous sexual encounters has receded a bit! ");
	}
	previous_Apropos2Vstate = _Apropos2Vstate;
    _Apropos2Vstate = a_value;
}
void SNMIPapyrus::set_Apropos2Astate(RE::StaticFunctionTag*, float a_value)
{
	if (_suppress_next_Apropos2Astate_update) {
		_suppress_next_Apropos2Astate_update = false;
		previous_Apropos2Astate = a_value;
		_Apropos2Astate = a_value;
		return;
	}
	const bool enableAproposThoughts = SNMI::GetSettings().enableAproposThoughts;
	if (enableAproposThoughts && a_value > _Apropos2Astate) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_with_LILLITH_DEBUG_WINDOW("From the sexual encounter that just happened or is progressing, you now have more pain in your anus.  Express that pain and make clear that in your response, that this pain in your ass was caused by too rough fucking!");
	}
	if (enableAproposThoughts && a_value < _Apropos2Astate) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_with_LILLITH_DEBUG_WINDOW("Your anus is healing and the pain has eased.  Express your relief about the reduced pain in your response and make it clear that it is about the anal pain from previous sexual encounters and not some other source!  Make it especially clear, that some healing has occured and your pain is less now.");
	}
	previous_Apropos2Astate = _Apropos2Astate;
    _Apropos2Astate = a_value;
}
void SNMIPapyrus::set_Apropos2Ostate(RE::StaticFunctionTag*, float a_value)
{
	if (_suppress_next_Apropos2Ostate_update) {
		_suppress_next_Apropos2Ostate_update = false;
		previous_Apropos2Ostate = a_value;
		_Apropos2Ostate = a_value;
		return;
	}
	const bool enableAproposThoughts = SNMI::GetSettings().enableAproposThoughts;
	if (enableAproposThoughts && a_value > _Apropos2Ostate) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_with_LILLITH_DEBUG_WINDOW("The sexual encounter that just happened has left you with more pain in your mouth or throat.  Express that pain and make clear that in your response, that this pain in your mouth or throat was caused by too rough mouth fucking!");
	}
	if (enableAproposThoughts && a_value < _Apropos2Ostate) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_with_LILLITH_DEBUG_WINDOW("Your mouth and throat are healing and the pain has eased.  Express your relief about the reduced pain in your response and make it clear that it is about the mouth/throat pain from previous sexual encounters and not some other source!  Make it especially clear, that some healing has occured and your pain is less now.");
	}
	previous_Apropos2Ostate = _Apropos2Ostate;
    _Apropos2Ostate = a_value;
}

void SNMIPapyrus::SetMilkMax(RE::StaticFunctionTag*, float a_value)
{
    _milkMax = a_value;
    SKSE::log::info("Note:  Milk MAXIMUM-LEVEL updated VIA PUSH FROM PAPYRUS: {}", a_value);
	previous_milk_max_level = a_value;  // update the previous level for the next check
}

void SNMIPapyrus::SetLactacidLevel(RE::StaticFunctionTag*, float a_value)
{
    _lactacidLevel = a_value;
	if (_suppress_next_lactacid_level_update) {
		_suppress_next_lactacid_level_update = false;
		previous_lactacid_level = a_value;
		return;
	}
	// float lactacid_max = 4.0;
    SKSE::log::info("Note:  Lactacid level updated VIA PUSH FROM PAPYRUS: {}", a_value);
	// So let's do some additional checks here:  If the level just went above 50% of max, this is worthy of a special thought.
	if ( (previous_lactacid_level <= 0 ) && (a_value > 0) ) {
		if (SNMI::GetSettings().enableMilkThoughts) {
			DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("You just received lactacid into your body, which you didn't have before!  This means that your breasts are going to start producing milk now!  Say so and let us know how that makes you feel!  And make it clear that you speak about your breasts and the milk in your response and also make sure that you mention the lactacid, that's causing it all!");
			DumpThoughts::reset_lactacid_added_speech_timestamp();  // reset the timestamp for the last speech about lactacid being added, so that we can later check if the player is talking about it in a timely manner.
			SKSE::log::info("Note:  Lactacid-level-update thought 1 was delivered.");
		} else {
			SKSE::log::info("Note:  Lactacid-level-update thought 1 was not delivered because EnableMilkThoughts is disabled.");
		}
	}
	if ( (previous_lactacid_level > 0 ) &&  (a_value > previous_lactacid_level) ) {
		if (!DumpThoughts::too_early_for_next_lactacid_speech()) {
			if (SNMI::GetSettings().enableMilkThoughts) {
				DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("You just received more lactacid into your body on top of the level you had already!  This means that your breasts are going to be producing milk for even longer time!  Say so and let us know how that makes you feel!  And make it clear that you speak about your breasts and the milk in your response and also make sure that you mention the lactacid, that's causing it all!");
				DumpThoughts::reset_lactacid_added_speech_timestamp();  // reset the timestamp for the last speech about lactacid being added, so that we can later check if the player is talking about it in a timely manner.
				SKSE::log::info("Note:  Lactacid-level-update thought 2 was delivered.");
			} else {
				SKSE::log::info("Note:  Lactacid-level-update thought 2 was not delivered because EnableMilkThoughts is disabled.");
			}
		}
	}
	previous_lactacid_level = a_value;  // update the previous level for the next check
}

void SNMIPapyrus::SetLactacidMax(RE::StaticFunctionTag*, float a_value)
{
    _lactacidMax = a_value;
	// float lactacid_max = 4.0;
    SKSE::log::info("Note:  Lactacid MAXIMUM-LEVEL updated VIA PUSH FROM PAPYRUS: {}", a_value);
/*	if ( (previous_lactacid_max_level > 0.15 ) && (a_value <= 0.15) ) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Your breasts are now sucked dry and have no more milk!  Say so and let us know how that makes you feel!  And make it clear that you speak about your breasts and the milk in your response!");
	}
	if ( (previous_lactacid_max_level < 0.5f * lactacid_max) &&  (previous_lactacid_max_level > 0.01f ) && (a_value >= 0.5f * lactacid_max) ) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Your breasts are filling with milk and have just reached half of their capacity!  Say so and let us know what you are thinking!  And make it clear that you speak about your breasts and the milk in your response!");
	}
	if ( (previous_lactacid_max_level < lactacid_max) && (a_value >= lactacid_max) ) {
		DumpThoughts::throw_out_IMPORTANT_TTS_thought_message("Your breasts are filling with milk and have just reached their maximum capacity!  Milk might start to leak from your breasts at any time now.  Say so and let us know how you feel about that!  And make it clear that you speak about your breasts and the milk in your response!");
	}	
*/	
	previous_lactacid_max_level = a_value;  // update the previous level for the next check
}



void SNMIPapyrus::SetMilkString(RE::StaticFunctionTag*, std::string s_value)
{
    _milkString = s_value;
	if (_suppress_next_milk_string_update) {
		_suppress_next_milk_string_update = false;
		previous_milk_string = s_value;
	}
    SKSE::log::info("Note:  Milk string updated VIA PUSH FROM PAPYRUS: {}", s_value);
}

void SNMIPapyrus::SetYpsConditionString(RE::StaticFunctionTag*, std::string s_value)
{
    _yps_condition_string = s_value;
    SKSE::log::info("Note:  Yps condition string updated VIA PUSH FROM PAPYRUS: {}", s_value);
}



float SNMIPapyrus::GetMilkLevel()     //  Here we must NOT use static.  That keyword belongs into the class definition only.
{    return _milkLevel;   }

float SNMIPapyrus::GetMaidLevel()     //  Here we must NOT use static.  That keyword belongs into the class definition only.
{    return _maidLevel;   }



float SNMIPapyrus::GetMilkMax()     //  Here we must NOT use static.  That keyword belongs into the class definition only.
{    return _milkMax;   }
std::string SNMIPapyrus::GetMilkString()     //  Here we must NOT use static.  That keyword belongs into the class definition only.
{    return _milkString;   }
void SNMIPapyrus::SetKeepaliveLevel(RE::StaticFunctionTag*, float a_value)
{
    _keepaliveLevel = a_value;
    SKSE::log::info("Note:  Keepalive level updated VIA PUSH FROM PAPYRUS: {}", a_value);
}
float SNMIPapyrus::GetKeepaliveLevel()     //  Here we must NOT use static.  That keyword belongs into the class definition only.
{    return _keepaliveLevel;   }
bool SNMIPapyrus::IsDebugLoggingEnabled(RE::StaticFunctionTag*)
{
    const auto& settings = SNMI::GetSettings();
    return settings.enablePlugin && settings.debugLogging;
}

bool SNMIPapyrus::Register(RE::BSScript::IVirtualMachine* a_vm)
{
    const bool enabled = SNMI::GetSettings().enablePlugin;
    // Keep every native signature bound while substituting no-ops in disabled mode.
    const auto registerAction = [a_vm, enabled]<typename... Args>(const char* name, void (*callback)(Args...)) {
        a_vm->RegisterFunction(name, "SNMI_Native", enabled ? callback : +[](Args...) {});
    };

    a_vm->RegisterFunction("IsDebugLoggingEnabled", "SNMI_Native", IsDebugLoggingEnabled);
    registerAction("OnDCursesEventTriggered", handle_dev_curses::on_event_triggered);
    registerAction("SetMilkLevel", SetMilkLevel);
    registerAction("SetMilkMax", SetMilkMax);
    registerAction("SetLactacidLevel", SetLactacidLevel);
    registerAction("SetLactacidMax", SetLactacidMax);
    registerAction("SetMilkString", SetMilkString);
    registerAction("SetKeepaliveLevel", SetKeepaliveLevel);
    registerAction("SetMaidLevel", SetMaidLevel);

    registerAction("set_yps_AddictionLevel", set_yps_AddictionLevel);
    registerAction("set_yps_AddictionBuff", set_yps_AddictionBuff);
    registerAction("set_yps_HeelsWorn", set_yps_HeelsWorn);

    registerAction("set_Apropos2Vstate", set_Apropos2Vstate);
    registerAction("set_Apropos2Astate", set_Apropos2Astate);
    registerAction("set_Apropos2Ostate", set_Apropos2Ostate);

    registerAction("set_lovesickness_flag", set_lovesickness_flag);
    registerAction("set_lovesickness_euphoria", set_lovesickness_euphoria);

    registerAction("SetYpsConditionString", SetYpsConditionString);
    return true;
}

std::string SNMIPapyrus::GetYpsConditionString()     //  Here we must NOT use static.  That keyword belongs into the class definition only.
{    return _yps_condition_string;   }


void SNMIPapyrus::handle_mme_milk_value_changes_and_produce_thoughts_from_them()
{
	if (_suppress_next_milk_string_update) {
		return;
	}
    SKSE::log::info("Note:  handle_mme_milk_value_changes_and_produce_thoughts_from_them WAS CALLED!!!");

	// Now, PERIODICALLY, we take care of changes in the values of other mods.  We put this here, because this gets
	// triggered reasonably often.  
	float current_milk = SNMIPapyrus::GetMilkLevel();
	float current_keepalive = SNMIPapyrus::GetKeepaliveLevel();
	float current_maid_level = SNMIPapyrus::GetMaidLevel();
	
	std::string current_milk_string = SNMIPapyrus::GetMilkString();
	SKSE::log::info("Current Keepalive: {}", current_keepalive);  
	SKSE::log::info("Current milk level is: {}", current_milk);
	SKSE::log::info("Current maid level is: {}", current_maid_level);
	SKSE::log::info("Current milk string is: {}", current_milk_string);
	SKSE::log::info("PREVIOUS milk string is: {}", previous_milk_string);


	// We check if there is a change in the milk string

	if ( (std::strcmp(current_milk_string.c_str() , previous_milk_string.c_str()) == 0)   ||  (std::strcmp(previous_milk_string.c_str() , "No milk string HISTORY defined yet!") == 0)  ||  (std::strcmp(previous_milk_string.c_str() , "No milk string defined IN PLUGIN yet!") == 0)) {
		// There was no change in milk string OR it was still the startup value, so nothing much to do here, except kill the startup value.
		previous_milk_string = current_milk_string;  // Update the previous milk string to the current one for the next comparison.
	} else {
		// There was a change in milk string
		if (SNMI::GetSettings().enableMilkThoughts) {
			DumpThoughts::throw_out_TTS_thought_message("Due to milk slowly accumulating in her breasts, " + current_milk_string);
		} else {
			SKSE::log::info("Note:  Milk-string-change thought was not delivered because EnableMilkThoughts is disabled.");
		}
		previous_milk_string = current_milk_string;  // Update the previous milk string to the current one for the next comparison.			
	}

	SKSE::log::info("Note:  handle_mme_milk_value_changes_and_produce_thoughts_from_them FINISHED!!!");

}
