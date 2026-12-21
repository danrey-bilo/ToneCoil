#pragma once
#include "LocalAudioId.h"

namespace tonecoil::localAudio
{
inline constexpr char outputKey[] = "output_db";
inline constexpr double minOutputDb = -60., maxOutputDb = 12.;

inline bool isNam(std::string_view id)
{
    return hasNamPrefix(id) && isId(id);
}

inline bool canKeepTrim(std::string_view previous, std::string_view replacement)
{
    return isId(previous) && isId(replacement) && hasNamPrefix(previous) == hasNamPrefix(replacement);
}

inline bool validOutput(std::string_view key, double db)
{
    return key == outputKey && db >= minOutputDb && db <= maxOutputDb;
}
}
