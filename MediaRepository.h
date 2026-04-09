#pragma once
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>
#include <memory>
#include <vector>
#include <string>
#include "Media.h"
#include "Game.h"
#include "TVShow.h"
#include "Movie.h"

// ──────────────────────────────────────────────
//  DATABASE CONFIG — edit these to match yours
// ──────────────────────────────────────────────
struct DBConfig {
    std::string host     = "tcp://127.0.0.1:3306";
    std::string user     = "root";
    std::string password = "password";   // <-- CHANGE THIS
    std::string database = "fluid_curator";
};

// ──────────────────────────────────────────────
//  MediaRepository — All DB operations
// ──────────────────────────────────────────────
class MediaRepository {
private:
    sql::mysql::MySQL_Driver*       driver;
    std::unique_ptr<sql::Connection> conn;
    DBConfig cfg;

public:
    explicit MediaRepository(const DBConfig& config = DBConfig{});
    ~MediaRepository() = default;

    // Query helpers
    std::vector<std::shared_ptr<Media>> getAllMedia();
    std::shared_ptr<Media>              getMediaByID(int id);
    std::vector<std::shared_ptr<Media>> getMediaByType(const std::string& type);
    double                              getAvgScore(int mediaID);

    // DML
    int  addGame(const Game& g, const std::string& releaseDate, const std::string& ageRating, const std::string& synopsis, const std::string& poster);
    int  addMovie(const Movie& m, const std::string& releaseDate, const std::string& ageRating, const std::string& synopsis, const std::string& poster);
    bool deleteMedia(int mediaID);

private:
    std::shared_ptr<Media> buildMediaFromRow(sql::ResultSet* rs);
};
