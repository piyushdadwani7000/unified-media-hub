#pragma once
#include <string>
#include <iostream>
#include <iomanip>

// ──────────────────────────────────────────────
//  BASE CLASS: Media
//  Demonstrates: Encapsulation, Abstraction
// ──────────────────────────────────────────────
class Media {
protected:
    int         mediaID;
    std::string title;
    std::string releaseDate;
    std::string ageRating;
    std::string synopsis;
    std::string posterURL;
    std::string pros;
    std::string cons;
    double      avgScore;

public:
    // Constructor Overloading (OOP Requirement)
    explicit Media(const std::string& title)
        : mediaID(0), title(title), ageRating("NR"), avgScore(0.0) {}

    Media(const std::string& title,
          const std::string& releaseDate,
          const std::string& ageRating)
        : mediaID(0), title(title), releaseDate(releaseDate),
          ageRating(ageRating), avgScore(0.0) {}

    Media(int id, const std::string& title, const std::string& releaseDate,
          const std::string& ageRating, const std::string& synopsis,
          const std::string& posterURL, const std::string& pros, 
          const std::string& cons, double avgScore)
        : mediaID(id), title(title), releaseDate(releaseDate),
          ageRating(ageRating), synopsis(synopsis), posterURL(posterURL),
          pros(pros), cons(cons), avgScore(avgScore) {}

    virtual ~Media() = default;

    // Pure virtual — forces subclasses to implement (Polymorphism)
    virtual std::string getType() const = 0;
    virtual void displayDetails() const {
        std::cout << "[Media] " << title
                  << " (" << releaseDate << ") | "
                  << ageRating << " | Score: "
                  << std::fixed << std::setprecision(1) << avgScore << "\n";
    }

    // Operator Overloading: compare by avgScore (OOP Requirement)
    bool operator>(const Media& other) const {
        return this->avgScore > other.avgScore;
    }

    // Getters
    int         getMediaID()    const { return mediaID; }
    std::string getTitle()      const { return title; }
    std::string getReleaseDate()const { return releaseDate; }
    std::string getAgeRating()  const { return ageRating; }
    std::string getSynopsis()   const { return synopsis; }
    std::string getPosterURL()  const { return posterURL; }
    std::string getPros()       const { return pros; }
    std::string getCons()       const { return cons; }
    double      getAvgScore()   const { return avgScore; }

    void setAvgScore(double s)  { avgScore = s; }
    void setMediaID(int id)     { mediaID  = id; }
};
