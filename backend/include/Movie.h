#pragma once
#include "Media.h"

// ──────────────────────────────────────────────
//  DERIVED CLASS: Movie
// ──────────────────────────────────────────────
class Movie : public Media {
private:
    std::string director;
    int         duration;   // minutes
    std::string studio;
    std::string language;

public:
    Movie(const std::string& title, const std::string& director, int duration)
        : Media(title), director(director), duration(duration) {}

    Movie(int id, const std::string& title, const std::string& releaseDate,
          const std::string& ageRating, const std::string& synopsis,
          const std::string& posterURL, const std::string& pros,
          const std::string& cons, double avgScore,
          const std::string& director, int duration,
          const std::string& studio, const std::string& language)
        : Media(id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore),
          director(director), duration(duration), studio(studio), language(language) {}

    void displayDetails() const override {
        std::cout << "[MOVIE] " << title << "\n"
                  << "  Director: " << director        << "\n"
                  << "  Duration: " << duration        << " min\n"
                  << "  Studio  : " << studio          << "\n"
                  << "  Score   : " << std::fixed << std::setprecision(1) << avgScore << "\n";
    }

    std::string getType()     const override { return "MOVIE";    }
    std::string getDirector() const { return director;  }
    int         getDuration() const { return duration;  }
    std::string getStudio()   const { return studio;    }
    std::string getLanguage() const { return language;  }
};


// ──────────────────────────────────────────────
//  DERIVED CLASS: Podcast
// ──────────────────────────────────────────────
class Podcast : public Media {
private:
    std::string host;
    std::string network;
    int         episodes;
    int         avgDuration;
    std::string category;

public:
    Podcast(const std::string& title, const std::string& host)
        : Media(title), host(host), episodes(0), avgDuration(0) {}

    Podcast(int id, const std::string& title, const std::string& releaseDate,
            const std::string& ageRating, const std::string& synopsis,
            const std::string& posterURL, const std::string& pros,
            const std::string& cons, double avgScore,
            const std::string& host, const std::string& network,
            int episodes, int avgDuration, const std::string& category)
        : Media(id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore),
          host(host), network(network), episodes(episodes),
          avgDuration(avgDuration), category(category) {}

    void displayDetails() const override {
        std::cout << "[PODCAST] " << title << "\n"
                  << "  Host       : " << host        << "\n"
                  << "  Episodes   : " << episodes    << "\n"
                  << "  Avg Length : " << avgDuration << " min\n"
                  << "  Category   : " << category    << "\n";
    }

    std::string getType()        const override { return "PODCAST";  }
    std::string getHost()        const { return host;        }
    std::string getNetwork()     const { return network;     }
    int         getEpisodes()    const { return episodes;    }
    int         getAvgDuration() const { return avgDuration; }
    std::string getCategory()    const { return category;    }
};
