#include "handle_config_ini_file.h"
#include <Windows.h>
#include <filesystem>
#include <cerrno>
#include <cwchar>
#include <cwctype>
#include <limits>
#include <optional>
#include <string_view>

namespace
{
    SNMI::Settings settings;

    constexpr REL::Version minimumConfigVersion{ 0, 7, 5 };

    constexpr std::optional<REL::Version> ParseConfigVersion(std::wstring_view value)
    {
        REL::Version version;
        for (std::size_t part = 0; part < 4; ++part) {
            if (value.empty() || value.front() < L'0' || value.front() > L'9') {
                return std::nullopt;
            }

            unsigned int component = 0;
            while (!value.empty() && value.front() >= L'0' && value.front() <= L'9') {
                component = component * 10 + (value.front() - L'0');
                if (component > std::numeric_limits<REL::Version::value_type>::max()) {
                    return std::nullopt;
                }
                value.remove_prefix(1);
            }
            version[part] = static_cast<REL::Version::value_type>(component);

            if (value.empty()) {
                return part >= 2 ? std::optional{ version } : std::nullopt;
            }
            if (value.front() != L'.') {
                return std::nullopt;
            }
            value.remove_prefix(1);
        }
        return std::nullopt;
    }

    void CheckConfigVersion(const std::filesystem::path& configPath)
    {
        wchar_t value[64]{};
        const auto length = GetPrivateProfileStringW(L"General", L"ConfigVersion", L"", value, 64, configPath.c_str());
        std::wstring_view versionText(value, length);
        while (!versionText.empty() && std::iswspace(versionText.front())) {
            versionText.remove_prefix(1);
        }
        while (!versionText.empty() && std::iswspace(versionText.back())) {
            versionText.remove_suffix(1);
        }
        const auto version = length < 63 ? ParseConfigVersion(versionText) : std::nullopt;
        const auto runningVersion = SKSE::PluginDeclaration::GetSingleton()->GetVersion();
        if (!version || *version < minimumConfigVersion) {
            const auto minimum = std::format(L"{}.{}.{}", minimumConfigVersion.major(), minimumConfigVersion.minor(), minimumConfigVersion.patch());
            const auto found = version ? version->wstring(L".") : versionText.empty() ? L"missing" : L"invalid";
            SKSE::log::warn("INI ConfigVersion is missing, invalid, or below the supported minimum ({}). Loading recognized settings.", minimumConfigVersion.string("."));
            const auto message = std::format(
                L"The SkyrimNetMessagelessImmersion.ini ConfigVersion is {}. The minimum supported version is {}.\n\n"
                L"Your recognized settings will still load. To update the INI, copy your settings into the INI shipped with SNMI.\n\n{}",
                found, minimum, configPath.native());
            MessageBoxW(nullptr, message.c_str(), L"SkyrimNetMessagelessImmersion configuration", MB_OK | MB_ICONWARNING | MB_TASKMODAL);
        } else if (*version > runningVersion) {
            SKSE::log::warn("INI ConfigVersion {} is newer than SNMI {}. Unrecognized settings will be ignored.",
                version->string("."), runningVersion.string("."));
        }
    }

    std::filesystem::path GetPluginDirectory()
    {
        HMODULE module = nullptr;

        GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&GetPluginDirectory),
            &module);

        wchar_t path[MAX_PATH];

        GetModuleFileNameW(
            module,
            path,
            MAX_PATH);

        return std::filesystem::path(path).parent_path();
    }
}

namespace SNMI
{
    Settings& GetSettings()
    {
        return settings;
    }

    void LoadSettings()
    {
        const auto configPath = GetPluginDirectory() / L"SkyrimNetMessagelessImmersion.ini";
        SKSE::log::info("Trying to read config file now.  If you use MO2, the base tree position of the expected file location will appear to be in the real game folder, not your mod directory.  That is normal.  The rest of the path is what counts.  For debugging purposes we still print the internal expected location:  Expected location = {}", configPath.string());
        CheckConfigVersion(configPath);

        settings.enablePlugin = GetPrivateProfileIntW(L"General", L"EnablePlugin", 1, configPath.c_str()) != 0;
        if (!settings.enablePlugin) {
            SKSE::log::info("SkyrimNetMessagelessImmersion is disabled by EnablePlugin=0 in the INI.");
        }

        settings.debugLogging = GetPrivateProfileIntW(L"General", L"DebugLogging", 0, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.debug.  New variable value = {}", settings.debugLogging);
        if (!settings.debugLogging) {
            SKSE::log::info("DebugLogging has been disabled by you via a setting in the SkyrimNetMessagelessImmersion.ini file. From here onwards, only warnings and errors will be logged.");
        }
        spdlog::set_level(settings.debugLogging ? spdlog::level::trace : spdlog::level::warn);

		settings.enablePlayerDirtThoughts = GetPrivateProfileIntW(L"Thoughts", L"EnablePlayerDirtThoughts", 1, configPath.c_str()) != 0;
		SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enablePlayerDirtThoughts.  New variable value = {}", settings.enablePlayerDirtThoughts);

        settings.enableMilkThoughts = GetPrivateProfileIntW(L"Thoughts", L"EnableMilkThoughts", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableMilkThoughts.  New variable value = {}", settings.enableMilkThoughts);

        settings.enableAproposThoughts = GetPrivateProfileIntW(L"Thoughts", L"EnableAproposThoughts", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableAproposThoughts.  New variable value = {}", settings.enableAproposThoughts);

        settings.enableANDNudityThoughts = GetPrivateProfileIntW(L"Thoughts", L"EnableANDNudityThoughts", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableANDNudityThoughts.  New variable value = {}", settings.enableANDNudityThoughts);

        settings.enableSLSFthoughts = GetPrivateProfileIntW(L"Thoughts", L"enableSLSFthoughts", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableSLSFthoughts.  New variable value = {}", settings.enableSLSFthoughts);

        settings.SLSFthoughtThreshold = GetPrivateProfileIntW(L"Thoughts", L"SLSFthoughtThreshold", 5, configPath.c_str());
        if (settings.SLSFthoughtThreshold < 0) {
            settings.SLSFthoughtThreshold = 5;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.SLSFthoughtThreshold.  New variable value = {}", settings.SLSFthoughtThreshold);

        settings.SLSFthoughtCooldown = GetPrivateProfileIntW(L"Thoughts", L"SLSFthoughtCooldown", 300, configPath.c_str());
        if (settings.SLSFthoughtCooldown < 0) {
            settings.SLSFthoughtCooldown = 300;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.SLSFthoughtCooldown.  New variable value = {}", settings.SLSFthoughtCooldown);

        settings.enableConstantWhining = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhining", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhining.  New variable value = {}", settings.enableConstantWhining);

        settings.enableConstantWhiningAboutApropos = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutApropos", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutApropos.  New variable value = {}", settings.enableConstantWhiningAboutApropos);

        settings.cooldownForConstantWhiningAboutAproposOral = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutAproposOral", 195, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutAproposOral < 0) {
            settings.cooldownForConstantWhiningAboutAproposOral = 195;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutAproposOral.  New variable value = {}", settings.cooldownForConstantWhiningAboutAproposOral);

        settings.cooldownForConstantWhiningAboutAproposVaginal = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutAproposVaginal", 200, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutAproposVaginal < 0) {
            settings.cooldownForConstantWhiningAboutAproposVaginal = 200;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutAproposVaginal.  New variable value = {}", settings.cooldownForConstantWhiningAboutAproposVaginal);

        settings.cooldownForConstantWhiningAboutAproposAnal = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutAproposAnal", 205, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutAproposAnal < 0) {
            settings.cooldownForConstantWhiningAboutAproposAnal = 205;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutAproposAnal.  New variable value = {}", settings.cooldownForConstantWhiningAboutAproposAnal);

        settings.enableConstantWhiningAboutFatigue = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutFatigue", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutFatigue.  New variable value = {}", settings.enableConstantWhiningAboutFatigue);

        settings.cooldownForConstantWhiningAboutFatigue = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutFatigue", 215, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutFatigue < 0) {
            settings.cooldownForConstantWhiningAboutFatigue = 215;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutFatigue.  New variable value = {}", settings.cooldownForConstantWhiningAboutFatigue);

        settings.enableConstantWhiningAboutHunger = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutHunger", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutHunger.  New variable value = {}", settings.enableConstantWhiningAboutHunger);

        settings.cooldownForConstantWhiningAboutHunger = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutHunger", 220, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutHunger < 0) {
            settings.cooldownForConstantWhiningAboutHunger = 220;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutHunger.  New variable value = {}", settings.cooldownForConstantWhiningAboutHunger);

        settings.enableConstantWhiningAboutThirst = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutThirst", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutThirst.  New variable value = {}", settings.enableConstantWhiningAboutThirst);

        settings.cooldownForConstantWhiningAboutThirst = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutThirst", 225, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutThirst < 0) {
            settings.cooldownForConstantWhiningAboutThirst = 225;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutThirst.  New variable value = {}", settings.cooldownForConstantWhiningAboutThirst);

        settings.enableConstantWhiningAboutDirt = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutDirt", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutDirt.  New variable value = {}", settings.enableConstantWhiningAboutDirt);

        settings.cooldownForConstantWhiningAboutDirt = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutDirt", 210, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutDirt < 0) {
            settings.cooldownForConstantWhiningAboutDirt = 210;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutDirt.  New variable value = {}", settings.cooldownForConstantWhiningAboutDirt);

        settings.enableConstantWhiningAboutArousal = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutArousal", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutArousal.  New variable value = {}", settings.enableConstantWhiningAboutArousal);

        settings.cooldownForConstantWhiningAboutArousal = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutArousal", 190, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutArousal < 0) {
            settings.cooldownForConstantWhiningAboutArousal = 190;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutArousal.  New variable value = {}", settings.cooldownForConstantWhiningAboutArousal);

        settings.enableConstantWhiningAboutSickness = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutSickness", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutSickness.  New variable value = {}", settings.enableConstantWhiningAboutSickness);

        settings.enableConstantWhiningAboutBimboCorruption = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutBimboCorruption", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutBimboCorruption.  New variable value = {}", settings.enableConstantWhiningAboutBimboCorruption);

        settings.cooldownForConstantWhiningAboutBimboCorruption = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutBimboCorruption", 185, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutBimboCorruption < 0) {
            settings.cooldownForConstantWhiningAboutBimboCorruption = 185;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutBimboCorruption.  New variable value = {}", settings.cooldownForConstantWhiningAboutBimboCorruption);

        settings.enableConstantWhiningAboutYpsHeels = GetPrivateProfileIntW(L"Thoughts", L"EnableConstantWhiningAboutYpsHeels", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableConstantWhiningAboutYpsHeels.  New variable value = {}", settings.enableConstantWhiningAboutYpsHeels);

        settings.cooldownForConstantWhiningAboutYpsHeels = GetPrivateProfileIntW(L"Thoughts", L"CooldownForConstantWhiningAboutYpsHeels", 180, configPath.c_str());
        if (settings.cooldownForConstantWhiningAboutYpsHeels < 0) {
            settings.cooldownForConstantWhiningAboutYpsHeels = 180;
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.cooldownForConstantWhiningAboutYpsHeels.  New variable value = {}", settings.cooldownForConstantWhiningAboutYpsHeels);

        settings.enableLicensesPlayerOppressionThoughts = GetPrivateProfileIntW(L"Thoughts", L"EnableLicensesPlayerOppressionThoughts", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableLicensesPlayerOppressionThoughts.  New variable value = {}", settings.enableLicensesPlayerOppressionThoughts);

        settings.enableDirectPushOfYPSThoughtsToSkyrimNetPlayerThoughts = GetPrivateProfileIntW(L"Thoughts", L"EnableDirectPushOfYPSThoughtsToSkyrimNetPlayerThoughts", 1, configPath.c_str()) != 0;
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.enableDirectPushOfYPSThoughtsToSkyrimNetPlayerThoughts.  New variable value = {}", settings.enableDirectPushOfYPSThoughtsToSkyrimNetPlayerThoughts);

        settings.updateInterval = GetPrivateProfileIntW(L"Timing", L"UpdateInterval", 5, configPath.c_str());
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.updateInterval.  New variable value = {}", settings.updateInterval);

        settings.silenceRequiredBeforeSpontaneousStatusWhining = 90;
        wchar_t silenceValue[64]{};
        const auto silenceLength = GetPrivateProfileStringW(L"Timing", L"SilenceRequiredBeforeSpontaneousStatusWhining", L"", silenceValue, 64, configPath.c_str());
        if (silenceLength > 0 && silenceLength < 63) {
            wchar_t* end = nullptr;
            errno = 0;
            const auto seconds = std::wcstol(silenceValue, &end, 10);
            const bool parsed = end != silenceValue;
            while (std::iswspace(*end)) {
                ++end;
            }
            if (parsed && *end == L'\0' && errno != ERANGE && seconds >= 0 && seconds <= std::numeric_limits<int>::max()) {
                settings.silenceRequiredBeforeSpontaneousStatusWhining = static_cast<int>(seconds);
            }
        }
        SKSE::log::info("Finished reading (or defaulting to fallback for) config variable settings.silenceRequiredBeforeSpontaneousStatusWhining.  New variable value = {}", settings.silenceRequiredBeforeSpontaneousStatusWhining);
    }
}
