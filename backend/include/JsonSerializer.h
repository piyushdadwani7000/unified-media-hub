#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <memory>
#include <vector>
#include "Media.h"
#include "Game.h"
#include "TVShow.h"
#include "Movie.h"

// ──────────────────────────────────────────────
//  JsonSerializer — converts C++ objects → JSON
//  (Manual serialization, no external JSON lib
//   needed for Crow which embeds nlohmann::json)
// ──────────────────────────────────────────────
class JsonSerializer {
public:
    static std::string escape(const std::string& s) {
        std::string out;
        for (char c : s) {
            if (c == '"')  out += "\\\"";
            else if (c == '\\') out += "\\\\";
            else if (c == '\n') out += "\\n";
            else           out += c;
        }
        return out;
    }

    static std::string mediaToJson(const std::shared_ptr<Media>& m) {
        if (!m) return "null";
        std::ostringstream j;
        j << std::fixed << std::setprecision(1);
        j << "{"
          << "\"id\":"          << m->getMediaID()                   << ","
          << "\"title\":\""     << escape(m->getTitle())             << "\","
          << "\"releaseDate\":\"" << escape(m->getReleaseDate())     << "\","
          << "\"ageRating\":\""  << escape(m->getAgeRating())        << "\","
          << "\"synopsis\":\""   << escape(m->getSynopsis())         << "\","
          << "\"posterURL\":\""  << escape(m->getPosterURL())        << "\","
          << "\"type\":\""       << m->getType()                     << "\","
          << "\"pros\":\""       << escape(m->getPros())             << "\","
          << "\"cons\":\""       << escape(m->getCons())             << "\","
          << "\"avgScore\":"     << m->getAvgScore();

        // Type-specific fields
        if (m->getType() == "GAME") {
            auto g = std::dynamic_pointer_cast<Game>(m);
            j << ",\"platform\":\""  << escape(g->getPlatform())  << "\""
              << ",\"developer\":\"" << escape(g->getDeveloper()) << "\""
              << ",\"publisher\":\"" << escape(g->getPublisher()) << "\""
              << ",\"genre\":\""     << escape(g->getGenre())     << "\""
              << ",\"sysreq\":{"
              <<   "\"minRAM\":"     << g->getMinRAM()
              << ",\"minStorage\":"  << g->getMinStorage()
              << ",\"recRAM\":"      << g->getRecRAM()
              << ",\"recStorage\":"  << g->getRecStorage()
              << "}";
        } else if (m->getType() == "TVSHOW") {
            auto t = std::dynamic_pointer_cast<TVShow>(m);
            j << ",\"network\":\""   << escape(t->getNetwork())    << "\""
              << ",\"seasons\":"      << t->getSeasons()
              << ",\"episodes\":"     << t->getEpisodes()
              << ",\"status\":\""    << escape(t->getStatus())     << "\""
              << ",\"showRunner\":\"" << escape(t->getShowRunner()) << "\"";
        } else if (m->getType() == "MOVIE") {
            auto mv = std::dynamic_pointer_cast<Movie>(m);
            j << ",\"director\":\"" << escape(mv->getDirector()) << "\""
              << ",\"duration\":"   << mv->getDuration()
              << ",\"studio\":\""   << escape(mv->getStudio())   << "\""
              << ",\"language\":\"" << escape(mv->getLanguage()) << "\"";
        } else if (m->getType() == "PODCAST") {
            auto p = std::dynamic_pointer_cast<Podcast>(m);
            j << ",\"host\":\""       << escape(p->getHost())        << "\""
              << ",\"network\":\""    << escape(p->getNetwork())     << "\""
              << ",\"episodes\":"     << p->getEpisodes()
              << ",\"avgDuration\":"  << p->getAvgDuration()
              << ",\"category\":\""   << escape(p->getCategory())    << "\"";
        }

        j << "}";
        return j.str();
    }

    static std::string mediaListToJson(const std::vector<std::shared_ptr<Media>>& list) {
        std::string out = "[";
        for (size_t i = 0; i < list.size(); ++i) {
            if (i > 0) out += ",";
            out += mediaToJson(list[i]);
        }
        out += "]";
        return out;
    }
};
