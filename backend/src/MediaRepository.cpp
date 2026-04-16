#include "MediaRepository.h"
#include <stdexcept>
#include <iostream>

MediaRepository::MediaRepository(const DBConfig& config) : cfg(config) {
    // ---------------------------------------------------------
    // PRESENTATION CONCEPT 6: DBMS connection to the front end
    // Initializing the MySQL standard driver and establishing
    // a secure TCP connection to the backend database.
    // ---------------------------------------------------------
    try {
        // ---------------------------------------------------------
        // PRESENTATION CONCEPT: C++ AS A CONNECTOR
        // We use sql::mysql::MySQL_Driver to broker the TCP connection
        // ---------------------------------------------------------
        driver = sql::mysql::get_mysql_driver_instance();
        conn.reset(driver->connect(cfg.host, cfg.user, cfg.password));
        conn->setSchema(cfg.database);
        std::cout << "[DB] Connected to MySQL: " << cfg.database << "\n";
    } catch (sql::SQLException& e) {
        throw std::runtime_error(std::string("[DB] Connection failed: ") + e.what());
    }
}

// ─── Private helper: build the right subclass from a JOIN row ───────────────
std::shared_ptr<Media> MediaRepository::buildMediaFromRow(sql::ResultSet* rs) {
    int         id          = rs->getInt("MediaID");
    std::string title       = rs->getString("Title");
    std::string releaseDate = rs->getString("ReleaseDate");
    std::string ageRating   = rs->getString("AgeRating");
    std::string synopsis    = rs->getString("Synopsis");
    std::string posterURL   = rs->getString("PosterURL");
    std::string pros        = rs->getString("Pros");
    std::string cons        = rs->getString("Cons");
    std::string mediaType   = rs->getString("MediaType");
    double      avgScore    = rs->getDouble("AvgScore");

    if (mediaType == "GAME") {
        return std::make_shared<Game>(
            id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore,
            rs->getString("Platform"),
            rs->getString("Developer"),
            rs->getString("Publisher"),
            rs->getString("Genre"),
            rs->getInt("MinRAM"),
            rs->getInt("MinStorage"),
            rs->getInt("RecRAM"),
            rs->getInt("RecStorage")
        );
    } else if (mediaType == "TVSHOW") {
        return std::make_shared<TVShow>(
            id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore,
            rs->getString("Network"),
            rs->getInt("Seasons"),
            rs->getInt("Episodes"),
            rs->getString("Status"),
            rs->getString("ShowRunner")
        );
    } else if (mediaType == "MOVIE") {
        return std::make_shared<Movie>(
            id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore,
            rs->getString("Director"),
            rs->getInt("Duration"),
            rs->getString("Studio"),
            rs->getString("Language")
        );
    } else { // PODCAST
        return std::make_shared<Podcast>(
            id, title, releaseDate, ageRating, synopsis, posterURL, pros, cons, avgScore,
            rs->getString("PodcastHost"),
            rs->getString("PodcastNetwork"),
            rs->getInt("PodcastEpisodes"),
            rs->getInt("AvgDuration"),
            rs->getString("Category")
        );
    }
}

// ─── Mega JOIN query — fetches all types in a single pass ───────────────────
// ---------------------------------------------------------
// PRESENTATION CONCEPT 1: DML (Data Manipulation Language)
// PRESENTATION CONCEPT 4: Use of Joins
// We use LEFT JOIN to combine the base MEDIA table with
// GAME, TVSHOW, MOVIE, and PODCAST tables sequentially.
// ---------------------------------------------------------
std::vector<std::shared_ptr<Media>> MediaRepository::getAllMedia() {
    const std::string sql = R"(
        SELECT
            m.MediaID, m.Title, m.ReleaseDate, m.AgeRating,
            IFNULL(m.Synopsis,'') AS Synopsis,
            IFNULL(m.PosterURL,'') AS PosterURL,
            IFNULL(m.Pros,'') AS Pros,
            IFNULL(m.Cons,'') AS Cons,
            m.MediaType,
            ROUND(CalculateAvgScore(m.MediaID), 1) AS AvgScore,
            -- GAME
            IFNULL(g.Platform,'')   AS Platform,
            IFNULL(g.Developer,'')  AS Developer,
            IFNULL(g.Publisher,'')  AS Publisher,
            IFNULL(g.Genre,'')      AS Genre,
            IFNULL(g.MinRAM,0)      AS MinRAM,
            IFNULL(g.MinStorage,0)  AS MinStorage,
            IFNULL(g.RecRAM,0)      AS RecRAM,
            IFNULL(g.RecStorage,0)  AS RecStorage,
            -- TVSHOW
            IFNULL(tv.Network,'')   AS Network,
            IFNULL(tv.Seasons,0)    AS Seasons,
            IFNULL(tv.Episodes,0)   AS Episodes,
            IFNULL(tv.Status,'')    AS Status,
            IFNULL(tv.ShowRunner,'') AS ShowRunner,
            -- MOVIE
            IFNULL(mv.Director,'')  AS Director,
            IFNULL(mv.Duration,0)   AS Duration,
            IFNULL(mv.Studio,'')    AS Studio,
            IFNULL(mv.Language,'English') AS Language,
            -- PODCAST
            IFNULL(p.Host,'')       AS PodcastHost,
            IFNULL(p.Network,'')    AS PodcastNetwork,
            IFNULL(p.Episodes,0)    AS PodcastEpisodes,
            IFNULL(p.AvgDuration,0) AS AvgDuration,
            IFNULL(p.Category,'')   AS Category
        FROM MEDIA m
        LEFT JOIN GAME    g  ON m.MediaID = g.MediaID  AND m.MediaType = 'GAME'
        LEFT JOIN TVSHOW  tv ON m.MediaID = tv.MediaID AND m.MediaType = 'TVSHOW'
        LEFT JOIN MOVIE   mv ON m.MediaID = mv.MediaID AND m.MediaType = 'MOVIE'
        LEFT JOIN PODCAST p  ON m.MediaID = p.MediaID  AND m.MediaType = 'PODCAST'
        ORDER BY m.MediaID
    )";

    std::vector<std::shared_ptr<Media>> results;
    try {
        // ---------------------------------------------------------
        // PRESENTATION CONCEPT: CREATE CURSOR FOR THE DATABASE
        // stmt serves as our statement (cursor) handle
        // ---------------------------------------------------------
        std::unique_ptr<sql::Statement> stmt(conn->createStatement());
        
        // ---------------------------------------------------------
        // PRESENTATION CONCEPT: EXECUTE SQL QUERIES
        // executeQuery runs our DML string actively on the database
        // ---------------------------------------------------------
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery(sql));
        
        // rs->next() moves the cursor through the result rows one by one
        while (rs->next()) {
            results.push_back(buildMediaFromRow(rs.get()));
        }
    } catch (sql::SQLException& e) {
        std::cerr << "[DB] getAllMedia error: " << e.what() << "\n";
    }
    return results;
}

std::shared_ptr<Media> MediaRepository::getMediaByID(int id) {
    const std::string sql = R"(
        SELECT
            m.MediaID, m.Title, m.ReleaseDate, m.AgeRating,
            IFNULL(m.Synopsis,'') AS Synopsis,
            IFNULL(m.PosterURL,'') AS PosterURL,
            IFNULL(m.Pros,'') AS Pros,
            IFNULL(m.Cons,'') AS Cons,
            m.MediaType,
            ROUND(CalculateAvgScore(m.MediaID), 1) AS AvgScore,
            IFNULL(g.Platform,'')   AS Platform,  IFNULL(g.Developer,'')  AS Developer,
            IFNULL(g.Publisher,'')  AS Publisher,  IFNULL(g.Genre,'')      AS Genre,
            IFNULL(g.MinRAM,0)      AS MinRAM,     IFNULL(g.MinStorage,0)  AS MinStorage,
            IFNULL(g.RecRAM,0)      AS RecRAM,     IFNULL(g.RecStorage,0)  AS RecStorage,
            IFNULL(tv.Network,'')   AS Network,    IFNULL(tv.Seasons,0)    AS Seasons,
            IFNULL(tv.Episodes,0)   AS Episodes,   IFNULL(tv.Status,'')    AS Status,
            IFNULL(tv.ShowRunner,'') AS ShowRunner,
            IFNULL(mv.Director,'')  AS Director,   IFNULL(mv.Duration,0)   AS Duration,
            IFNULL(mv.Studio,'')    AS Studio,     IFNULL(mv.Language,'English') AS Language,
            IFNULL(p.Host,'')       AS PodcastHost, IFNULL(p.Network,'')   AS PodcastNetwork,
            IFNULL(p.Episodes,0)    AS PodcastEpisodes, IFNULL(p.AvgDuration,0) AS AvgDuration,
            IFNULL(p.Category,'')   AS Category
        FROM MEDIA m
        LEFT JOIN GAME    g  ON m.MediaID = g.MediaID  AND m.MediaType = 'GAME'
        LEFT JOIN TVSHOW  tv ON m.MediaID = tv.MediaID AND m.MediaType = 'TVSHOW'
        LEFT JOIN MOVIE   mv ON m.MediaID = mv.MediaID AND m.MediaType = 'MOVIE'
        LEFT JOIN PODCAST p  ON m.MediaID = p.MediaID  AND m.MediaType = 'PODCAST'
        WHERE m.MediaID = ?
    )";

    try {
        // PRESENTATION CONCEPT: CREATE CURSOR FOR THE DATABASE (Prepared Statement)
        std::unique_ptr<sql::PreparedStatement> pstmt(conn->prepareStatement(sql));
        pstmt->setInt(1, id);
        
        // PRESENTATION CONCEPT: EXECUTE SQL QUERIES
        std::unique_ptr<sql::ResultSet> rs(pstmt->executeQuery());
        
        // rs->next() uses the cursor to fetch the row
        if (rs->next()) return buildMediaFromRow(rs.get());
    } catch (sql::SQLException& e) {
        std::cerr << "[DB] getMediaByID error: " << e.what() << "\n";
    }
    return nullptr;
}

std::vector<std::shared_ptr<Media>> MediaRepository::getMediaByType(const std::string& type) {
    auto all = getAllMedia();
    std::vector<std::shared_ptr<Media>> filtered;
    for (auto& m : all)
        if (m->getType() == type) filtered.push_back(m);
    return filtered;
}

double MediaRepository::getAvgScore(int mediaID) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            conn->prepareStatement("SELECT CalculateAvgScore(?) AS Avg"));
        pstmt->setInt(1, mediaID);
        std::unique_ptr<sql::ResultSet> rs(pstmt->executeQuery());
        if (rs->next()) return rs->getDouble("Avg");
    } catch (sql::SQLException& e) {
        std::cerr << "[DB] getAvgScore error: " << e.what() << "\n";
    }
    return 0.0;
}

bool MediaRepository::deleteMedia(int mediaID) {
    try {
        std::unique_ptr<sql::PreparedStatement> pstmt(
            conn->prepareStatement("DELETE FROM MEDIA WHERE MediaID = ?"));
        pstmt->setInt(1, mediaID);
        pstmt->execute();
        return true;
    } catch (sql::SQLException& e) {
        std::cerr << "[DB] deleteMedia error: " << e.what() << "\n";
        return false;
    }
}
