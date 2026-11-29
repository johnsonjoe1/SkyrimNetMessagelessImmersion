#pragma once

#include "SKSE/SKSE.h"

#include <string_view>

namespace handle_battlefuck
{
	void reset_scene(std::string_view reason);
	void reset_game_session_state();
	bool has_insertion_occurred();
	bool has_push_down_occurred();
	bool has_attacker_undressed();
	bool try_handle_mod_event(const SKSE::ModCallbackEvent* a_event);
}
