#include "log.h"
#include "RE/Skyrim.h"
#include "SKSE/SKSE.h"
#include "misc.h"
#include "handle_battlefuck.h"
#include <string_view>
#include <unordered_set>
#include <regex>

namespace logger = SKSE::log;

std::string final_lillith_message;
static std::string current_animation_status = "not_in_a_scene";   // by default, we assume no SL scene is going on.
static std::string current_battlefuck_status = "not_in_a_scene";   // by default, we assume no BATTLEFUCK scene is going on.
static auto last_scene_status_refresh_timestamp = std::chrono::steady_clock::now();
static auto last_battlefuck_status_refresh_timestamp = std::chrono::steady_clock::now();

std::string item_name_for_thought_prompt(std::string_view a_name)
{
	// Repeat to remove nested bracketed annotations as well.
	static const std::regex bracketed_parts(R"(\([^()]*\)|\[[^\[\]]*\]|\{[^{}]*\}|<[^<>]*>)");
	static const std::regex roman_numbers(R"(\b(?:VIII|VII|VI|IV|III|II|V|I)\b)");
	static const std::regex whitespace(R"(\s+)");
	std::string name(a_name);
	while (std::regex_search(name, bracketed_parts)) {
		name = std::regex_replace(name, bracketed_parts, " ");
	}
	name = std::regex_replace(name, roman_numbers, " ");
	name = std::regex_replace(name, whitespace, " ");
	if (!name.empty() && name.front() == ' ') {
		name.erase(0, 1);
	}
	if (!name.empty() && name.back() == ' ') {
		name.pop_back();
	}
	return name;
}


bool cooldown_has_passed(std::chrono::steady_clock::time_point last_timestamp, int cooldown_seconds)
{
	auto now = std::chrono::steady_clock::now();
	auto runtime = std::chrono::duration_cast<std::chrono::seconds>(now - last_timestamp);
	return runtime.count() >= cooldown_seconds;
}


void handle_timeout_for_stale_scenes() {
	constexpr auto maximum_seconds_since_scene_status_refresh = 10 * 60;
	const auto now = std::chrono::steady_clock::now();
	if (player_is_in_BATTLEFUCK_scene() &&
		std::chrono::duration_cast<std::chrono::seconds>(now - last_battlefuck_status_refresh_timestamp).count() >
			maximum_seconds_since_scene_status_refresh) {
		handle_battlefuck::reset_scene(std::format("timeout after {} seconds", maximum_seconds_since_scene_status_refresh));
	}

	// If we are not in a scene, then we don't need to check for stale scenes.
	if (current_animation_status == "not_in_a_scene") {
		return;  
	}
	
	// If we ARE in a scene, we record the time we since last time the status was bumped to "in-a-scene".
	auto runtime = std::chrono::duration_cast<std::chrono::seconds>(now - last_scene_status_refresh_timestamp);
	SKSE::log::info("Time since last refresh or set of in_a_scene property (for filtering SL scenes): {} seconds", runtime.count());

	// If we are in a scene, but the last in-a-scene bump is more than 10 minutes ago, we force the status back to "not_in_a_scene" to prevent runaway scenes.
	if (runtime.count() > maximum_seconds_since_scene_status_refresh) {
		SKSE::log::info("This scene is going on more than {} seconds.  It may have run away.  We should reset to no-scene, just to be safe.", maximum_seconds_since_scene_status_refresh);
		LillithOnlyBox(std::format("SNMI:  This scene is going on more than {} seconds.  It may have run away.  We reset to no-scene, just to be safe.", maximum_seconds_since_scene_status_refresh));
		set_current_animation_status("not_in_a_scene", std::format("timeout after {} seconds", maximum_seconds_since_scene_status_refresh));
	}
}

bool player_is_in_ANY_SL_scene() {
	return current_animation_status == "in_a_scene";
}

bool player_is_in_BATTLEFUCK_scene() {
	return current_battlefuck_status == "in_a_scene";
}


void set_current_animation_status(std::string_view a_status, std::string_view reason_for_set_current_animation_status)
{
	current_animation_status = std::string(a_status);
	if (current_animation_status == "in_a_scene") {
		last_scene_status_refresh_timestamp = std::chrono::steady_clock::now();
	} else if (current_animation_status == "not_in_a_scene") {
		// do nothing here
	} else {
		// This is a bug and needs to be addressed
		SKSE::log::error("Unexpected animation status: {}", current_animation_status);

		RE::DebugMessageBox(("SNMI: Unexpected animation status: " + current_animation_status).c_str());  // Show the message in a message box if the player's name is Lillith.
	}
	SKSE::log::info("Current animation status updated to: {}.  Reason: {}", current_animation_status, reason_for_set_current_animation_status);
}

void set_current_battlefuck_status(std::string_view a_status, std::string_view reason_for_set_current_battlefuck_status)
{
	current_battlefuck_status = std::string(a_status);
	if (current_battlefuck_status == "in_a_scene") {
		last_battlefuck_status_refresh_timestamp = std::chrono::steady_clock::now();
	} else if (current_battlefuck_status == "not_in_a_scene") {
		// do nothing here
	} else {
		// This is a bug and needs to be addressed
		SKSE::log::error("Unexpected battlefuck status: {}", current_battlefuck_status);

		RE::DebugMessageBox(("SNMI: Unexpected battlefuck status: " + current_battlefuck_status).c_str());  // Show the message in a message box if the player's name is Lillith.
	}
	SKSE::log::info("Current battlefuck status updated to: {}.  Reason: {}", current_battlefuck_status, reason_for_set_current_battlefuck_status);
}

void LillithOnlyHUDmessage(std::string_view a_message)
{
	final_lillith_message = std::string("SNMI: LILLITH: ");
	final_lillith_message += a_message;
	if (strcmp(RE::PlayerCharacter::GetSingleton()->GetName() , "Lillith") == 0)
	{
		RE::SendHUDMessage::ShowHUDMessage(final_lillith_message.c_str());  // Show the message in the HUD if the player's name is Lillith.
	} else {
		SKSE::log::info("LILLITH-HUD-REDIRECTED-TO-LOG: {}", a_message);  // Otherwise, log the message to the console.
	}  
}
void LillithOnlyBox(std::string_view a_message)
{
	/*  ORIGINAL:
	if (strcmp(RE::PlayerCharacter::GetSingleton()->GetName() , "Lillith") == 0)
	{
		RE::DebugMessageBox(("SNMI:  An unhandled mod-event was discovered: " + debug_message).c_str());
	} else {
		SKSE::log::info("SNMI:  An unhandled mod-event was discovered: {}", debug_message);
	}  
	*/
	final_lillith_message = std::string("SNMI: LILLITH: ");
	final_lillith_message += a_message;
	if (strcmp(RE::PlayerCharacter::GetSingleton()->GetName() , "Lillith") == 0)
	{
		RE::DebugMessageBox(final_lillith_message.c_str());  // Show the message in a message box if the player's name is Lillith.
	} else {
		SKSE::log::info("LILLITH-MESSAGEBOX-REDIRECTED-TO-LOG: {}", a_message);  // Otherwise, log the message to the console.
	}  
}

void PrintSlots(std::uint32_t mask)
{
    for (int i = 0; i < 32; i++)
    {
        if (mask & (1u << i))
        {
            logger::info("    uses slot {}", i + 30);
        }
    }
}
