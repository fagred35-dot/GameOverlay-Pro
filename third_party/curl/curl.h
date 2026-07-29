#ifndef CURL_H_MOCK
#define CURL_H_MOCK

// ==============================================================================
// Заглушка libcurl (для автономной сборки тестов)
// ==============================================================================

#include <string>

typedef void CURL;
typedef int CURLcode;
const int CURLE_OK = 0;

inline CURL* curl_easy_init() { return (CURL*)0x100; }
inline void curl_easy_cleanup(CURL*) {}
inline void curl_global_init(long) {}
inline void curl_global_cleanup() {}

#endif // CURL_H_MOCK
