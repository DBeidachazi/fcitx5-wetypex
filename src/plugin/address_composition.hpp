#pragma once

#include <string_view>

namespace wetype {

// Address composition is recognized from the spelling itself. URL and email
// input fields still host ordinary Chinese pinyin, so their capability flags
// must not turn candidate digits or paging keys into literal characters.
inline bool addressComposition(std::string_view preedit) {
  return preedit.find_first_of("@._+-") != std::string_view::npos;
}

} // namespace wetype
