// SPDX-License-Identifier: GPL-3.0-or-later

#include "i18n.hpp"

#include "log.hpp"

#include <clocale>
#include <cstdlib>
#include <string>

namespace atelier::i18n {

void init(std::string_view language, bool verbose) {
    if (language.empty()) {
        std::setlocale(LC_ALL, "");
        if (verbose) {
            log::debug("locale initialised from environment");
        }
        return;
    }

    // Honour an explicit override from atelierrc by setting LANG/LC_ALL
    // before re-running setlocale.
    std::string lang_str{language};
#if defined(_WIN32)
    _putenv_s("LANG", lang_str.c_str());
    _putenv_s("LC_ALL", lang_str.c_str());
#else
    ::setenv("LANG", lang_str.c_str(), 1);
    ::setenv("LC_ALL", lang_str.c_str(), 1);
#endif
    std::setlocale(LC_ALL, "");
    if (verbose) {
        log::debug("locale switched to ", lang_str);
    }
}

}  // namespace atelier::i18n
