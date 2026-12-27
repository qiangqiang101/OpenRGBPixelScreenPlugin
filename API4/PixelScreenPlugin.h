/*---------------------------------------------------------*\
| OpenRGBMatrixTextPlugin.h                                 |
|                                                           |
|   OpenRGB Matrix Text Plugin                              |
|                                                           |
|   This file is part of the OpenRGB Matrix Text Plugin     |
|   project                                                 |
|   SPDX-License-Identifier: GPL-2.0-or-later               |
| \*---------------------------------------------------------*/

#pragma once

#include <QMenu>
#include <QObject>
#include <QWidget>
#include <QTimer>
#include <chrono>
#include <map>
#include <memory>
#include <unordered_map>
#include <mutex>
#include <vector>
#include <string>
#include <shared_mutex>
#include "OpenRGBPluginInterface.h"
#include "RGBController.h"
#include "LogManager.h"
#include "../common/DeviceUpdateVTableHook.h"
#include "../common/FramePacer.h"
#include "../common/OverlayPreview.h"
#include "../common/PixelArt.h"
#include "../common/SpanLayout.h"
#include "../common/SpotifyLyrics.h"

// Font structure representing a character's LED matrix layout
struct Glyph
{
    std::vector<std::vector<unsigned char>> grid;
    unsigned int width = 0;
    unsigned int height = 0;
};

// Target matrix zone structure
struct MatrixZoneTarget
{
    RGBController* controller;
    unsigned int zone_idx;
    std::string display_name;
    int width = 0;
    int height = 0;
};

// Per-device matrix settings structure
struct DeviceMatrixSettings
{
    bool enabled = false;
    int display_mode = 1;       // 0: Time, 1: Custom Text, 2: Pixel Art, 3: Pixel Art (alt), 4: Sensor Data, 5: Spotify Lyrics
    std::string font_size = "Medium"; // "Small", "Medium", "Large", "Chinese"
    std::string custom_text = "OpenRGB";
    std::string time_format = "hh:mm tt";
    std::string sensor_format = "CPU: [CPU\\Load\\CPU Total]";
    std::string lhm_url = "http://127.0.0.1:8085/data.json";
    int sensor_update_interval = 1000; // ms: 250, 500, 1000, 2000
    std::string pixel_art_json = "[ [1, 0, 0, 1], [0, 1, 1, 0], [0, 1, 1, 0], [1, 0, 0, 1] ]"; // 2D Pixel Art Matrix JSON
    int pixel_art_frame_ms = 200; // duration of each pixel art frame
    std::string scroll_direction = "Left"; // "Off", "Left", "Right", "Ping-Pong"
    int scroll_speed = 50;      // 1 to 100
    int fps = 20;               // 1 to 60 FPS
    unsigned char text_r = 255;
    unsigned char text_g = 255;
    unsigned char text_b = 255;
    bool invert_color = false;
    bool show_in_device_view = false;
    int padding_x = 0;
    int padding_y = 0;
    int text_align = 0; // 0: Start, 1: Center, 2: End

    int lyrics_idle_minutes = 10; // without music until the fallback is shown, 0: never
    int lyrics_fallback_mode = 0; // a display_mode other than 5
    int span_group = 0;    // 0: Off, same number: one continuous matrix
    int span_position = 1; // from left to right

    // Runtime state
    float scroll_offset = 0.0f;
    int ping_pong_direction = -1;
    std::chrono::steady_clock::time_point last_animation_update;
    double animation_accumulator = 0.0;
    std::shared_ptr<const pixelscreen::PixelArt> parsed_art; // cache of parsed_art_json
    std::string parsed_art_json;
};

// Part of a canvas shown by one enabled matrix.  Without a span it is all of it.
struct CanvasSlice
{
    const MatrixZoneTarget* target = nullptr;
    DeviceMatrixSettings*   own = nullptr;     // settings of the matrix itself
    DeviceMatrixSettings*   content = nullptr; // settings of the canvas
    int offset_x = 0;
    int canvas_width = 0;
    int canvas_height = 0;
};

struct MatrixTextSettings
{
    std::map<std::string, DeviceMatrixSettings> device_settings;

    DeviceMatrixSettings& GetForDevice(const std::string& display_name)
    {
        return device_settings[display_name];
    }
};

class PixelScreenTab;
class HardwareSensorManager;

using PixelScreenDeviceUpdateHook = pixelscreen::DeviceUpdateVTableHook<RGBController, 39, 40, 41>;

class PixelScreenPlugin : public QObject, public OpenRGBPluginInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID OpenRGBPluginInterface_IID FILE "PixelScreenPlugin.json")
    Q_INTERFACES(OpenRGBPluginInterface)

public:
    ~PixelScreenPlugin();

    /*-----------------------------------------------------*\
    | Plugin Information                                    |
    \*-----------------------------------------------------*/
    virtual OpenRGBPluginInfo   GetPluginInfo()                                                                 override;
    virtual unsigned int        GetPluginAPIVersion()                                                           override;

    /*-----------------------------------------------------*\
    | Plugin Functionality                                  |
    \*-----------------------------------------------------*/
    virtual void                Load(ResourceManagerInterface* resource_manager_ptr)                            override;
    virtual QWidget*            GetWidget()                                                                     override;
    virtual QMenu*              GetTrayMenu()                                                                   override;
    virtual void                Unload()                                                                        override;

    /*-----------------------------------------------------*\
    | Update Signals                                        |
    \*-----------------------------------------------------*/
    void                        ProfileManagerUpdated(unsigned int update_reason);
    void                        ResourceManagerUpdated(unsigned int update_reason);
    void                        SettingsManagerUpdated(unsigned int update_reason);

    DeviceMatrixSettings        GetDeviceSettings(const std::string& display_name);
    std::vector<std::string>    GetMatrixZoneNames();
    HardwareSensorManager*      GetSensorManager() const noexcept { return sensor_manager; }
    void                        SetSensorUpdateInterval(int interval);

    template<typename Update>
    void UpdateDeviceSettings(const std::string& display_name, Update update)
    {
        {
            std::lock_guard<std::mutex> lock(settings_mutex);
            update(settings.GetForDevice(display_name));
        }
        SaveSettings();
    }

public slots:
    void                        UpdateControllers();

private slots:
    void                        OnSensorTimerTimeout();
    void                        OnFrameTimerTimeout();
    void                        OnLyricsTimerTimeout();

public:
    /*-----------------------------------------------------*\
    | Plugin Global Variables                               |
    \*-----------------------------------------------------*/
    static ResourceManagerInterface*   api;

private:
    /*-----------------------------------------------------*\
    | User interface widget                                 |
    \*-----------------------------------------------------*/
    PixelScreenTab*                    ui = nullptr;
    HardwareSensorManager*             sensor_manager = nullptr;
    QTimer*                            sensor_timer = nullptr;
    QTimer*                            lyrics_timer = nullptr;
    pixelscreen::SpotifyLyrics*            spotify_lyrics = nullptr;
    QTimer*                            frame_timer = nullptr;
    MatrixTextSettings                 settings;
    std::mutex                         settings_mutex;
    pixelscreen::FramePacer            frame_pacer; // guarded by settings_mutex
    // Controllers whose color buffer currently contains the overlay, guarded by settings_mutex
    std::unordered_map<RGBController*, pixelscreen::OverlayPreview<RGBColor>> previews;

    // Target of OnControllerUpdated, null while no plugin is loaded
    static std::mutex                   instance_mutex;
    static PixelScreenPlugin*           instance;
    std::vector<MatrixZoneTarget>      matrix_zones;
    std::shared_mutex                  matrix_zones_mutex;
    std::vector<RGBController*>        hooked_controllers;
    
    // Font databases loaded from JSON
    std::map<std::string, Glyph>        small_letters;
    std::map<std::string, Glyph>        letters;
    std::map<std::string, Glyph>        large_letters;
    std::map<std::string, Glyph>        digits;
    std::map<std::string, Glyph>        small_digits;
    std::map<std::string, Glyph>        large_digits;
    std::map<std::string, Glyph>        zh_font;

    void                                LoadFonts();
    void                                LoadSettings();
    void                                SaveSettings();
    static void                         OnDeviceListChanged(void* arg);

    std::vector<std::string>            SplitUTF8(const std::string& str);
    int                                 GetSpacing(const std::string& ch, const std::string& font_size, bool time);
    Glyph                               GetGlyph(const std::string& ch, const std::string& font_size, bool time);
    std::string                         FormatDateTime(const std::string& format);
    void                                AdvanceAnimation(DeviceMatrixSettings& dev_settings, bool self_paced);
    void                                OverlayTextOnBuffer(const MatrixZoneTarget& target,
                                                            DeviceMatrixSettings& dev_settings,
                                                            const CanvasSlice& slice,
                                                            RGBColor* colors,
                                                            std::size_t color_count);
    std::vector<CanvasSlice>            GetCanvasSlices();
    const DeviceMatrixSettings*         FindShownContent(int display_mode);
    int                                 GetShownMode(const DeviceMatrixSettings& content) const;
    bool                                IsPreviewEnabled(RGBController* controller) const;
    void                                ComposeFrame(RGBController* controller,
                                                     bool advance_animation,
                                                     bool self_paced,
                                                     std::vector<RGBColor>& background,
                                                     std::vector<RGBColor>& frame);
    void                                RefreshPreview(RGBController* controller);
    void                                RemovePreviews();
    static void                         OnControllerUpdated(void* controller_arg);
    static void                         OnDeviceUpdateHook(void* callback_arg,
                                                           RGBController* controller,
                                                           const PixelScreenDeviceUpdateHook::OriginalCall& original_call);
    void                                SendOverlayFrame(RGBController* controller,
                                                         const PixelScreenDeviceUpdateHook::OriginalCall& original_call);
};

/*---------------------------------------------------------*\
| Logging mapping to QDebug for compatibility              |
\*---------------------------------------------------------*/
#include <QDebug>
#undef  LOG_FATAL
#undef  LOG_ERROR
#undef  LOG_WARNING
#undef  LOG_WARN
#undef  LOG_INFO
#define LOG_INFO(...)    qDebug(__VA_ARGS__)
#define LOG_ERROR(...)   qCritical(__VA_ARGS__)
#define LOG_WARNING(...) qWarning(__VA_ARGS__)
#define LOG_WARN(...)    LOG_WARNING(__VA_ARGS__)
