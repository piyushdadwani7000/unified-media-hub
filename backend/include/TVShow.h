#pragma once
#include "Media.h"

// ──────────────────────────────────────────────
//  DERIVED CLASS: TVShow
//  Demonstrates: Inheritance, Polymorphism
// ──────────────────────────────────────────────
class TVShow : public Media {
private:
    std::string network;
    int         seasons;
    int         episodes;
    std::string status;
    std::string showRunner;

public:
    TVShow(const std::string& title, const std::string& network, int seasons)
        : Media(title), network(network), seasons(seasons), episodes(0) {}

    TVShow(int id, const std::string& title, const std::string& releaseDate,
           const std::string& ageRating, const std::string& synopsis,
           const std::string& posterURL, const std::string& pros,
           const std::string& cons, double avgScore,
           const std::string& network, int seasons, int episodes,
           const std::string& status, const std::string& showRunner)
        : Media(id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore),
          network(network), seasons(seasons), episodes(episodes),
          status(status), showRunner(showRunner) {}

    // Overriding displayDetails (Polymorphism)
    void displayDetails() const override {
        std::cout << "[TV SHOW] " << title << "\n"
                  << "  Network   : " << network    << "\n"
                  << "  Seasons   : " << seasons    << "\n"
                  << "  Episodes  : " << episodes   << "\n"
                  << "  Status    : " << status     << "\n"
                  << "  ShowRunner: " << showRunner << "\n"
                  << "  Score     : " << std::fixed << std::setprecision(1) << avgScore << "\n";
    }

    std::string getType()       const override { return "TVSHOW";    }
    std::string getNetwork()    const { return network;    }
    int         getSeasons()    const { return seasons;    }
    int         getEpisodes()   const { return episodes;   }
    std::string getStatus()     const { return status;     }
    std::string getShowRunner() const { return showRunner; }
};
