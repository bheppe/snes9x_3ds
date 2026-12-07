#ifndef _3DSSETTINGS_H_
#define _3DSSETTINGS_H_

// Per-layer 3D: how the layer depths are chosen
#define STEREO_DEPTH_MANUAL        0   // the five depth sliders
#define STEREO_DEPTH_RECOMMENDED   1   // list for known games, otherwise a general preset (default)
#define STEREO_DEPTH_AUTO          2   // estimated from layer scroll speeds, Recommended while nothing scrolls

// Depth profiles per game (A..D): how many there can be, and the scenes learned per profile
// for Switch Profile by Scene
#define STEREO_PROFILES_MAX        4
#define STEREO_SCENES_MAX          8

// How the depth profile in use is shown in game (StereoShowProfile)
#define STEREO_SHOW_OFF            0
#define STEREO_SHOW_SWITCH         1   // a message when it switches by itself
#define STEREO_SHOW_ALWAYS         2   // its letter in the top screen's corner

typedef struct {
    int     DepthMode;
    int     LayerDepth[5];
    int     Mode7Tilt;
} SStereoProfile;

#include <stdio.h>
#include <array>
#include <limits.h>
#include <3ds.h>

#ifndef VERSION_MAJOR
#define VERSION_MAJOR 0
#endif

#ifndef VERSION_MINOR
#define VERSION_MINOR 0
#endif

#ifndef VERSION_MICRO
#define VERSION_MICRO 0
#endif

#define SCREEN_TOP_WIDTH        400
#define SCREEN_BOTTOM_WIDTH     320
#define SCREEN_HEIGHT           240

#define SAVESLOTS_MAX   5

#define HOTKEY_OPEN_MENU            0
#define HOTKEY_FAST_FORWARD_TOGGLE  1
#define HOTKEY_SWAP_CONTROLLERS     2
#define HOTKEY_SCREENSHOT           3
#define HOTKEY_QUICK_SAVE           4
#define HOTKEY_QUICK_LOAD           5
#define HOTKEY_SAVE_SLOT_NEXT       6
#define HOTKEY_SAVE_SLOT_PREV       7
#define HOTKEY_FAST_FORWARD_HOLD    8
#define HOTKEY_SWAP_DEPTH_PROFILE   9
#define HOTKEY_TOGGLE_3D_LAYERS     10
#define HOTKEY_TOGGLE_GUIDE         11
#define HOTKEYS_COUNT   12

#define OPACITY_STEPS               20
#define SCANLINE_INTENSITY_MAX      8   // 47% brightness

#define MENU_ENTRY_CONTEXT_MENU     -2
#define MENU_CONTINUE_GAME          -3
#define MENU_SUBPAGE_ITEM_INFO      -4
#define MENU_ENTER_SUBPAGE          -100

namespace Setting {
    enum class ScreenFilter {
        Sharp,      // GPU_NEAREST
        Smooth,     // GPU_LINEAR
        Balanced,   // GPU_NEAREST base + low-alpha GPU_LINEAR overlay
    };

    enum class ScreenStretch {
        None,                  // 1:1 Native (256x224, 256x240)
        Aspect_4_3,            // Stretch width only to 298
        CrtAspect,             // Stretch width only to 292 (8:7 PAR)
        Fit_4_3,               // 4:3 Fit: Stretch to 320 x 240
        Fit_8_7,               // 8:7 Fit: Stretched when 224 lines, No Stretch when 240 lines (e.g. Super Mario Kart PAL)
        Full = 6,              // Fullscreen: Stretch to GameScreenWidth x 240
    };

    enum class ThumbnailMode {
        None,
        Boxart,
        Title,
        Gameplay,
    };

    enum class AssetMode {
        None,
        Default,       // Built-in
        Adaptive,      // Custom, else Default
        CustomOnly,    // Custom or nothing
    };

    enum class Theme {
        DarkMode,
        RetroArch,
        Original,
    };

    enum class Font {
        Tempesta,
        Ronda,
        Arial,
    };

    enum class Framerate {
        UseRomRegion,
        ForceFps60,
    };

    enum class Intensity3D {
        Standard,
        Medium,
        High,
    };

    enum class EnhancedResolution {
        Off,         // native 256px render
        Standard,    // 512px internal render (keeps 3D)
        Wide,        // 512px internal render + wide 800px screen (disables 3D)
    };
}

template <int Count>
struct ButtonMapping {
    std::array<u32, Count> MappingBitmasks;

    bool operator==(const ButtonMapping& other) const {
        return this->MappingBitmasks == other.MappingBitmasks;
    }

    bool IsHeld(u32 held3dsButtons) const {
        for (u32 mapping : MappingBitmasks) {
            if (mapping != 0 && (mapping & held3dsButtons) == mapping) {
                return true;
            }
        }

        return false;
    }

    void SetSingleMapping(u32 mapping) {
        SetDoubleMapping(mapping, 0);
    }

    void SetDoubleMapping(u32 mapping0, u32 mapping1) {
        if (Count > 0) {
            MappingBitmasks[0] = mapping0;
        }
        if (Count > 1) {
            MappingBitmasks[1] = mapping1;
        }
        if (Count > 2) {
            for (size_t i = 2; i < MappingBitmasks.size(); ++i) {
                MappingBitmasks[i] = 0;
            }
        }
    }
};

typedef struct {

    // --- GENERAL ---
    Setting::Theme Theme;
    Setting::Font Font;
    Setting::ThumbnailMode GameThumbnailType;
    gfxScreen_t GameScreen;
    bool Disable3DSlider;
    Setting::Intensity3D Intensity3D;
    bool LogFileEnabled;    // Write logs to sdmc:/3ds/snes9x_3ds/debug_<APP_VERSION>_session.log
    int CurrentSaveSlot;    // remember last used save slot (1 - 5)

    // --- FILE MENU ---
    char defaultDir[PATH_MAX];
    char lastSelectedDir[PATH_MAX];
    char lastSelectedFilename[NAME_MAX + 1];

    // --- RETROACHIEVEMENTS ---
    char RAUsername[32];
    char RAToken[64];

    // --- OSD & VIDEO ---
    Setting::AssetMode  GameOverlay;
    bool                GameOverlayAutoFit;
    int                 ScanlineIntensity;      // 0 - Off, 1..SCANLINE_INTENSITY_MAX - dark-row alpha
    Setting::AssetMode  GameScreenBg;
    int                 GameScreenBgOpacity;    // 20 - Maxium opacity
    Setting::AssetMode  SecondScreenBg;
    int                 SecondScreenBgOpacity;

    bool                ShowFPS;

    Setting::ScreenStretch ScreenStretch;
    Setting::ScreenFilter ScreenFilter;         // User preference for SNES_MAIN in stretched modes.
                                                // No Stretch enforces sharp (nearest) at render time.
    bool                CropEnabled;            // master toggle for the per-game crop/overscan settings
    int                 CropTop;                // top crop value in scanlines
    int                 CropBottom;             // bottom crop value in scanlines
    bool                Overscan;               // zoom (cropped) ingame screen to fit height
    bool                Stereo3DLayers;         // per-game: draw each BG/OBJ layer per eye with its own depth
    int                 StereoMode7Tilt;        // per-game: how far a Mode 7 floor's far end goes back, 0..8 (0 = flat)
    int                 StereoLayerDepth[5];    // BG1..BG4, OBJ: disparity in SNES pixels at full slider, -8..8
                                                // (positive = out of the screen, negative = behind it, 0 = screen plane)
    int                 StereoDepthMode;        // per-game: how the layer depths are chosen (STEREO_DEPTH_*)
    int                 StereoProfile;          // per-game: which depth profile is in use, 0 = A .. 3 = D
    int                 StereoProfiles;         // per-game: how many depth profiles there are, 2..STEREO_PROFILES_MAX
    SStereoProfile      StereoSaved[STEREO_PROFILES_MAX]; // per-game: the profiles; the one in use is in
                                                // StereoDepthMode, StereoLayerDepth and StereoMode7Tilt instead
                                                // (what the menu edits), its entry here is out of date
    int                 StereoAltDepthMode;     // only for the game config, which keeps profiles A and B as
    int                 StereoAltLayerDepth[5]; // upstream has it: the one in use and the other one (these);
    int                 StereoAltMode7Tilt;     // C and D, and which one is in use, go to configs/<game>.scn
    int                 StereoSceneSwitch;      // per-game: the profile follows the scene (scenes learned below)
    u32                 StereoScenes[STEREO_PROFILES_MAX][STEREO_SCENES_MAX]; // per-game: scene keys learned
                                                // per profile, newest first, 0 = empty (in configs/<game>.scn)
    int                 StereoShowProfile;      // per-game: STEREO_SHOW_*
    int                 SuperFXFast;            // per-game: 0 = Super FX at about its real speed, 1 = as fast as it can

    // --- GAME-SPECIFIC ---
    int                 MaxFrameSkips;          // 0 - disable,
                                                // 1 - enable (max 1 consecutive skipped frame)
                                                // 2 - enable (max 2 consecutive skipped frames)
                                                // 3 - enable (max 3 consecutive skipped frames)
                                                // 4 - enable (max 4 consecutive skipped frames)


    Setting::Framerate  Framerate;              // 0 - Default based on Game region
                                                // 1 - Force 60 FPS

    int                 PaletteFix;             // Palette In-Frame Changes
                                                //   1 - Enabled - Default.
                                                //   2 - Disabled - Style 1.
                                                //   3 - Disabled - Style 2.

    u8                  PaletteDeferBgMask;     // Advanced: skip re-rendering these BG layers on mid-frame
                                                // palette changes (bit i = LAYER_BGi). 0 - render all.

    bool                Mode7BilinearFilter;    // Bilinear filter for the Mode 7 background
                                                // texture. Default false; opt-in because it
                                                // changes the characteristic Mode 7 look.

    Setting::EnhancedResolution EnhancedResolution;  // Off / Standard (512px render) / 2x Screen (512px + wide)

    bool                RAEnabled;              // Enable RetroAchievements
    bool                RAChallengeIndicators;  // Game-screen badges for primed challenges
    bool                RAProgressIndicator;    // Game-screen badge + value for measured progress
    bool                RAEncoreMode;           // Re-attempt unlocked achievements

    int                 Volume;                 // 0: 100%, 1: 125%, 2: 150%, 3: 175%, 4: 200%
    int                 GlobalVolume;

    int                 AudioBuffer;            // wavebuf depth: 0=Low(4), 1=Normal(8), 2=High(16)

    bool                AutoSavestate;          // Automatically save the the current state when the emulator is closed or the game is changed
    bool                SaveStateScreenshots;   // Opt-in: save a screenshot next to each savestate

    int                 SRAMSaveInterval;       // SRAM Save Interval
                                                //   1 - 1 second.
                                                //   2 - 10 seconds
                                                //   3 - 60 seconds
                                                //   4 - Never

    bool                ForceSRAMWriteOnPause;  // If the SRAM should be written to SD even when no change was detected.
                                                // Some games (eg. Yoshi's Island) don't detect SRAM writes correctly.

    // --- CONTROLS ---
    std::array<::ButtonMapping<1>, HOTKEYS_COUNT> ButtonHotkeys;
    std::array<::ButtonMapping<1>, HOTKEYS_COUNT> GlobalButtonHotkeys;

    bool      BindCirclePad;                    // Use Circle Pad as D-Pad for gaming
    bool      GlobalBindCirclePad;

    std::array<std::array<int, 4>, 10> ButtonMapping;
    std::array<std::array<int, 4>, 10> GlobalButtonMapping;

    std::array<int, 8>   Turbo;                 // Turbo buttons: 0 - No turbo, 1 - Release/Press every alt frame.
                                                // Indexes: 0 - A, 1 - B, 2 - X, 3 - Y, 4 - L, 5 - R
    std::array<int, 8>   GlobalTurbo;

    bool      UseGlobalEmuControlKeys;          // Use global emulator control keys for all games
    bool      UseGlobalBindCirclePad;           // Use Circle Pad as D-Pad
    bool      UseGlobalButtonMappings;          // Use global button mappings for all games
    bool      UseGlobalTurbo;
    bool      UseGlobalVolume;

    // --- RUNTIME / CALCULATED ---
    // Not saved to config
    const char           *RootDir;

    gfxScreen_t         SecondScreen;
    int                 GameScreenWidth;
    int                 SecondScreenWidth;

    int                 StretchWidth;
    int                 StretchHeight;
    long                TicksPerFrame;

    bool                TurboMode;             // Effective fast-forward state (toggle and/or hold hotkeys)

    int                 StereoSoloLayer;       // Menu preview only: draw just this layer (0-3 = BG1-BG4, 4 = sprites), -1 = all
    int                 StereoHighlightLayer;  // Menu preview only: draw all layers, this one in a strong colour and the others in a pale
                                               // one (0-3 = BG1-BG4, 4 = sprites), -1 = off
    bool                StereoIsolateLayer;    // Menu: checked = show only the layer whose depth slider is selected,
                                               // unchecked = show all layers with the selected one highlighted. Not saved.

    bool                LayerEnabled[8];       // Debug: per-layer enable toggle, index = LAYER_ID
                                               // (BG0-3, OBJ, Backdrop, Color Math, Brightness).
                                               // All true by default.

    bool                isNew3DS;
    bool                isRomFsLoaded;
    bool                isRomLoaded;
    bool                isDirty;               // needs saving to disk
    bool                cheatsDirty;
    bool                menuTabDirty[4];
} S9xSettings3DS;

extern S9xSettings3DS settings3DS;

void settings3dsResetGlobalDefaults();
void settings3dsResetGameDefaults();
void settings3dsUpdate(bool includeGameSettings);
bool settingsSave(bool includeGameSettings);
void settings3dsApplyScreenLayout();
void settings3dsApplyScreenStretch();
void settings3dsSwapDepthProfile();            // the next depth profile (the hotkey)
void settings3dsSelectDepthProfile(int profile);
void settings3dsStoreDepthProfile();           // the one in use into StereoSaved
int settings3dsDepthProfilesForConfig();       // A or B in use and StereoAlt* the other, for the game config;
void settings3dsDepthProfilesAfterConfig(int inUse); // returns the one in use, to give back to this
void settings3dsDepthProfilesFromConfig();     // StereoSaved's A and B from what the game config read

const char *settings3dsGetAppVersion(const char *prefix, const char *suffix = NULL);

#endif
