-- ==============================================================================
-- GameOverlay Pro - Пример Lua-плагина: Игровой компас (example_compass.lua)
-- Рисует направления сторон света (N, NE, E, SE, S, SW, W, NW) в верхней части экрана
-- ==============================================================================

function init()
    print("[Lua Plugin] Компас инициализирован!")
end

function update(dt)
    -- Логика обновления азимута (если применимо)
end

function render()
    -- Рисуем панель компаса в центре сверху (x=860..1060, y=10)
    OverlayAPI.drawRect(860, 10, 200, 30, 0.1, 0.1, 0.1, 0.7)
    OverlayAPI.drawText("NW", 875, 17, 0.7, 0.7, 0.7, 1.0)
    OverlayAPI.drawText("N",  955, 15, 0.0, 1.0, 0.3, 1.0)
    OverlayAPI.drawText("NE", 1025, 17, 0.7, 0.7, 0.7, 1.0)
end

function shutdown()
    print("[Lua Plugin] Компас выгружен.")
end
