#pragma once
#include "Media.h"

// ──────────────────────────────────────────────
//  DERIVED CLASS: Game
//  Demonstrates: Inheritance, Polymorphism
// ──────────────────────────────────────────────
// ---------------------------------------------------------
// PRESENTATION CONCEPT 2: Inheritance
// The Game class inherits all base properties from Media,
// while expanding it with its own unique data members.
// ---------------------------------------------------------
class Game : public Media {
private:
    std::string platform;
    std::string developer;
    std::string publisher;
    std::string genre;
    int         minRAM;
    int         minStorage;
    int         recRAM;
    int         recStorage;

public:
    Game(const std::string& title,
         const std::string& platform,
         const std::string& developer)
        : Media(title), platform(platform), developer(developer),
          minRAM(8), minStorage(50), recRAM(16), recStorage(50) {}

    Game(int id, const std::string& title, const std::string& releaseDate,
         const std::string& ageRating, const std::string& synopsis,
         const std::string& posterURL, const std::string& pros,
         const std::string& cons, double avgScore,
         const std::string& platform, const std::string& developer,
         const std::string& publisher, const std::string& genre,
         int minRAM, int minStorage, int recRAM, int recStorage)
        : Media(id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore),
          platform(platform), developer(developer), publisher(publisher),
          genre(genre), minRAM(minRAM), minStorage(minStorage),
          recRAM(recRAM), recStorage(recStorage) {}

    // ---------------------------------------------------------
    // PRESENTATION CONCEPT 4: Overriding
    // This derived class overrides the pure virtual logic from
    // the parent class to strictly format Game-specific details.
    // ---------------------------------------------------------
    void displayDetails() const override {
        std::cout << "[GAME] " << title << "\n"
                  << "  Platform : " << platform   << "\n"
                  << "  Developer: " << developer  << "\n"
                  << "  Genre    : " << genre      << "\n"
                  << "  Score    : " << std::fixed << std::setprecision(1) << avgScore << "\n"
                  << "  Min  RAM : " << minRAM     << " GB | Storage: " << minStorage << " GB\n"
                  << "  Rec  RAM : " << recRAM     << " GB | Storage: " << recStorage << " GB\n";
    }

    std::string getType()      const override { return "GAME"; }
    std::string getPlatform()  const { return platform;   }
    std::string getDeveloper() const { return developer;  }
    std::string getPublisher() const { return publisher;  }
    std::string getGenre()     const { return genre;      }
    int getMinRAM()     const { return minRAM;     }
    int getMinStorage() const { return minStorage; }
    int getRecRAM()     const { return recRAM;     }
    int getRecStorage() const { return recStorage; }
};
