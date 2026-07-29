-- ==============================================================================
-- GameOverlay Pro - Lua-плагин: Now Playing (now_playing.lua)
-- Отображает текущий проигрываемый трек из Spotify / медиа-плеера
-- ==============================================================================

local current_track = "Cyberpunk OST - The Rebel Path"
local artist = "P. T. Adamczyk"
local playback_time = 124.5 -- секунд

function init()
    print("[Lua Plugin] Now Playing плагин загружен!")
end

function update(dt)
    playback_time = playback_time + dt
end

function render()
    -- Отображаем плашку в левом нижнем углу
    OverlayAPI.drawRect(20, 980, 320, 60, 0.08, 0.08, 0.1, 0.85)
    OverlayAPI.drawText("NOW PLAYING", 35, 990, 0.1, 0.8, 0.4, 1.0)
    OverlayAPI.drawText(artist .. " - " .. current_track, 35, 1010, 0.9, 0.9, 0.95, 1.0)
end

function shutdown()
    print("[Lua Plugin] Now Playing плагин остановлен.")
end
