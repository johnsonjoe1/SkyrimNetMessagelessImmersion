#pragma once

namespace SNMI
{
    struct Settings
    {
        bool enablePlugin{ true };
        bool debugLogging{ true };
		bool enablePlayerDirtThoughts{ true };
		bool enableMilkThoughts{ true };
        bool enableAproposThoughts{ true };
        bool enableANDNudityThoughts{ true };
        bool enableSLSFthoughts{ true };
        int SLSFthoughtThreshold{ 5 };
        int SLSFthoughtCooldown{ 300 };
        bool enableConstantWhining{ true };
        bool enableConstantWhiningAboutApropos{ true };
        int cooldownForConstantWhiningAboutAproposOral{ 195 };
        int cooldownForConstantWhiningAboutAproposVaginal{ 200 };
        int cooldownForConstantWhiningAboutAproposAnal{ 205 };
        bool enableConstantWhiningAboutFatigue{ true };
        int cooldownForConstantWhiningAboutFatigue{ 215 };
        bool enableConstantWhiningAboutHunger{ true };
        int cooldownForConstantWhiningAboutHunger{ 220 };
        bool enableConstantWhiningAboutThirst{ true };
        int cooldownForConstantWhiningAboutThirst{ 225 };
        bool enableConstantWhiningAboutDirt{ true };
        int cooldownForConstantWhiningAboutDirt{ 210 };
        bool enableConstantWhiningAboutArousal{ true };
        int cooldownForConstantWhiningAboutArousal{ 190 };
        bool enableConstantWhiningAboutSickness{ true };
        bool enableConstantWhiningAboutBimboCorruption{ true };
        int cooldownForConstantWhiningAboutBimboCorruption{ 185 };
        bool enableConstantWhiningAboutYpsHeels{ true };
        int cooldownForConstantWhiningAboutYpsHeels{ 180 };
        bool enableLicensesPlayerOppressionThoughts{ true };
        bool enableDirectPushOfYPSThoughtsToSkyrimNetPlayerThoughts{ true };
		int updateInterval{ 5 };
		int silenceRequiredBeforeSpontaneousStatusWhining{ 90 };
    };

    Settings& GetSettings();

    void LoadSettings();
}
