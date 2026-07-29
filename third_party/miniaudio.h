#ifndef MINIAUDIO_H_MOCK
#define MINIAUDIO_H_MOCK

// ==============================================================================
// Заглушка библиотеки miniaudio (для кроссплатформенных тестов)
// При сборке под Windows с реальной miniaudio используется полная версия.
// ==============================================================================

#include <string>

typedef struct {
    int sampleRate;
} ma_engine;

inline int ma_engine_init(void*, ma_engine*) { return 0; }
inline void ma_engine_uninit(ma_engine*) {}
inline int ma_engine_play_sound(ma_engine*, const char*, void*) { return 0; }

#endif // MINIAUDIO_H_MOCK
