-- ============================================================
--  THE FLUID CURATOR — MySQL Schema
--  Run this script first before starting the backend
-- ============================================================

DROP DATABASE IF EXISTS fluid_curator;
CREATE DATABASE fluid_curator;
USE fluid_curator;

-- ─────────────────────────────────────────────
--  PRESENTATION CONCEPT 1: DDL Commands
--  PRESENTATION CONCEPT 3: Constraints (PRIMARY KEY, ENUM, NOT NULL)
--  CORE MEDIA TABLE (Parent)
-- ─────────────────────────────────────────────
CREATE TABLE IF NOT EXISTS MEDIA (
    MediaID     INT          AUTO_INCREMENT PRIMARY KEY,
    Title       VARCHAR(255) NOT NULL,
    ReleaseDate DATE         NOT NULL,
    AgeRating   VARCHAR(10)  NOT NULL,
    MediaType   ENUM('MOVIE','TVSHOW','GAME','PODCAST') NOT NULL,
    Synopsis    TEXT,
    PosterURL   VARCHAR(512),
    Pros        TEXT,
    Cons        TEXT,
    CreatedAt   TIMESTAMP    DEFAULT CURRENT_TIMESTAMP
);

-- ─────────────────────────────────────────────
--  PRESENTATION CONCEPT 2: Table Relationships (One-to-One / Inheritance)
--  CHILD TABLES
-- ─────────────────────────────────────────────
CREATE TABLE IF NOT EXISTS MOVIE (
    MediaID     INT          PRIMARY KEY,
    Director    VARCHAR(255) NOT NULL,
    Duration    INT          NOT NULL COMMENT 'Minutes',
    Studio      VARCHAR(255),
    Budget      DECIMAL(15,2),
    Language    VARCHAR(50)  DEFAULT 'English',
    FOREIGN KEY (MediaID) REFERENCES MEDIA(MediaID) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS TVSHOW (
    MediaID     INT          PRIMARY KEY,
    Network     VARCHAR(255) NOT NULL,
    Seasons     INT          NOT NULL DEFAULT 1,
    Episodes    INT          NOT NULL,
    Status      ENUM('ONGOING','COMPLETED','CANCELLED') DEFAULT 'ONGOING',
    ShowRunner  VARCHAR(255),
    FOREIGN KEY (MediaID) REFERENCES MEDIA(MediaID) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS GAME (
    MediaID     INT          PRIMARY KEY,
    Platform    VARCHAR(255) NOT NULL,
    Developer   VARCHAR(255) NOT NULL,
    Publisher   VARCHAR(255),
    Genre       VARCHAR(100),
    MinRAM      INT          COMMENT 'GB',
    MinStorage  INT          COMMENT 'GB',
    RecRAM      INT          COMMENT 'GB',
    RecStorage  INT          COMMENT 'GB',
    FOREIGN KEY (MediaID) REFERENCES MEDIA(MediaID) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS PODCAST (
    MediaID     INT          PRIMARY KEY,
    Host        VARCHAR(255) NOT NULL,
    Network     VARCHAR(255),
    Episodes    INT          NOT NULL DEFAULT 0,
    AvgDuration INT          COMMENT 'Minutes per episode',
    Category    VARCHAR(100),
    FOREIGN KEY (MediaID) REFERENCES MEDIA(MediaID) ON DELETE CASCADE
);

-- ─────────────────────────────────────────────
--  EXTERNAL RATINGS
-- ─────────────────────────────────────────────
CREATE TABLE IF NOT EXISTS EXTERNALRATING (
    RatingID    INT          AUTO_INCREMENT PRIMARY KEY,
    MediaID     INT          NOT NULL,
    Source      VARCHAR(100) NOT NULL,
    Score       DECIMAL(4,1) NOT NULL,
    MaxScore    DECIMAL(4,1) NOT NULL DEFAULT 10.0,
    ReviewCount INT          DEFAULT 0,
    UNIQUE KEY uq_media_source (MediaID, Source),
    FOREIGN KEY (MediaID) REFERENCES MEDIA(MediaID) ON DELETE CASCADE
);

-- ─────────────────────────────────────────────
--  EDITORIAL REVIEWS
-- ─────────────────────────────────────────────
CREATE TABLE IF NOT EXISTS EDITORIALREVIEW (
    ReviewID    INT          AUTO_INCREMENT PRIMARY KEY,
    MediaID     INT          NOT NULL,
    Reviewer    VARCHAR(255) NOT NULL,
    Publication VARCHAR(255),
    Score       DECIMAL(4,1),
    Verdict     TEXT,
    Pros        TEXT,
    Cons        TEXT,
    ReviewDate  DATE,
    FOREIGN KEY (MediaID) REFERENCES MEDIA(MediaID) ON DELETE CASCADE
);

-- ─────────────────────────────────────────────
--  PRESENTATION CONCEPT 5: Stored Function
--  STORED FUNCTION: CalculateAvgScore
--  Calculates out of 10 score dynamically.
-- ─────────────────────────────────────────────
DELIMITER $$
DROP FUNCTION IF EXISTS CalculateAvgScore$$
CREATE FUNCTION CalculateAvgScore(p_MediaID INT)
RETURNS DECIMAL(5,2)
DETERMINISTIC
READS SQL DATA
BEGIN
    DECLARE avg_score DECIMAL(5,2);
    SELECT AVG((Score / MaxScore) * 10.0)
    INTO   avg_score
    FROM   EXTERNALRATING
    WHERE  MediaID = p_MediaID;
    RETURN IFNULL(avg_score, 0.00)
    ;
END$$
DELIMITER ;

-- ─────────────────────────────────────────────
--  PRESENTATION CONCEPT 5: Stored Procedure
--  STORED PROCEDURE: AddMediaEntry
--  Safely inserts into parent and child tables.
-- ─────────────────────────────────────────────
DELIMITER $$
DROP PROCEDURE IF EXISTS AddMediaEntry$$
CREATE PROCEDURE AddMediaEntry(
    IN p_title       VARCHAR(255),
    IN p_releaseDate DATE,
    IN p_ageRating   VARCHAR(10),
    IN p_mediaType   ENUM('MOVIE','TVSHOW','GAME','PODCAST'),
    IN p_synopsis    TEXT,
    IN p_posterURL   VARCHAR(512),
    IN p_pros        TEXT,
    IN p_cons        TEXT,
    -- GAME-specific
    IN p_platform    VARCHAR(255),
    IN p_developer   VARCHAR(255),
    IN p_publisher   VARCHAR(255),
    IN p_genre       VARCHAR(100),
    -- MOVIE-specific
    IN p_director    VARCHAR(255),
    IN p_duration    INT,
    IN p_studio      VARCHAR(255),
    -- TVSHOW-specific
    IN p_network     VARCHAR(255),
    IN p_seasons     INT,
    IN p_episodes    INT,
    -- PODCAST-specific
    IN p_host        VARCHAR(255),
    IN p_category    VARCHAR(100),
    OUT p_newMediaID INT
)
BEGIN
    DECLARE EXIT HANDLER FOR SQLEXCEPTION
    BEGIN
        ROLLBACK;
        RESIGNAL;
    END;

    START TRANSACTION;

    INSERT INTO MEDIA (Title, ReleaseDate, AgeRating, MediaType, Synopsis, PosterURL, Pros, Cons)
    VALUES (p_title, p_releaseDate, p_ageRating, p_mediaType, p_synopsis, p_posterURL, p_pros, p_cons);

    SET p_newMediaID = LAST_INSERT_ID();

    CASE p_mediaType
        WHEN 'GAME' THEN
            INSERT INTO GAME (MediaID, Platform, Developer, Publisher, Genre)
            VALUES (p_newMediaID, p_platform, p_developer, p_publisher, p_genre);
        WHEN 'MOVIE' THEN
            INSERT INTO MOVIE (MediaID, Director, Duration, Studio)
            VALUES (p_newMediaID, p_director, p_duration, p_studio);
        WHEN 'TVSHOW' THEN
            INSERT INTO TVSHOW (MediaID, Network, Seasons, Episodes)
            VALUES (p_newMediaID, p_network, p_seasons, p_episodes);
        WHEN 'PODCAST' THEN
            INSERT INTO PODCAST (MediaID, Host, Network, Category)
            VALUES (p_newMediaID, p_host, p_network, p_category);
    END CASE;

    COMMIT;
END$$
DELIMITER ;

-- ─────────────────────────────────────────────
--  PRESENTATION CONCEPT 1: DML Commands
--  SEED DATA (INSERT Statements)
-- ─────────────────────────────────────────────
INSERT INTO MEDIA (Title, ReleaseDate, AgeRating, MediaType, Synopsis, PosterURL, Pros, Cons) VALUES
('Elden Ring',           '2022-02-25', 'M',   'GAME',    'An open-world action RPG forged by FromSoftware and George R.R. Martin.', 'https://cdn.cloudflare.steamstatic.com/steam/apps/1245620/header.jpg', 'Breathtaking world design | Deep interconnected lore | Boss variety', 'Can feel overwhelming early on | Minor performance stutters'),
('Cyberpunk 2077',       '2020-12-10', 'M',   'GAME',    'A sprawling first-person RPG set in the dystopian Night City.', 'https://cdn.cloudflare.steamstatic.com/steam/apps/1091500/header.jpg', 'Stunning ray-traced visuals | Incredible narrative | Replayability', 'Took years to fix bugs | Driving physics feel floaty'),
('Dune: Part Two',       '2024-03-01', 'PG13','MOVIE',   'Paul Atreides unites with the Fremen to wage war against House Harkonnen.', 'https://image.tmdb.org/t/p/w500/czembW0Rk1Ke7lCJGahbOhdCuhx.jpg', 'Denis Villeneuve is a master | Jaw-dropping cinematography | Hans Zimmer score', 'Pacing in the second act | Ending feels abrupt'),
('Oppenheimer',          '2023-07-21', 'R',   'MOVIE',   'The story of the theoretical physicist who helped develop the atomic bomb.', 'https://image.tmdb.org/t/p/w500/8Gxv8gSFCU0XGDykEGv7zR1n2ua.jpg', 'Cillian Murphy masterclass | Practical effects | Pacing', 'Audio mixing makes dialogue hard to hear | 3 hour runtime'),
('Shōgun',               '2024-02-27', 'TV14','TVSHOW',  'A powerful English navigator becomes embroiled in feudal Japanese politics.', 'https://image.tmdb.org/t/p/w500/7O4iVfOMQmdCSxhOg4G5eTHnFJT.jpg', 'Exceptional production value | Beautifully authentic | Incredible cast', 'Subtitles require full attention | Slow political burn'),
('The Bear',             '2022-06-23', 'TVMA','TVSHOW',  'A young chef returns to Chicago to run the family sandwich shop.', 'https://image.tmdb.org/t/p/w500/sHFlbKS3WLqMnp9t2ghADIJFnuQ.jpg', 'Intensely realistic | Phenomenal acting out of nowhere | Soundtrack', 'Anxiety-inducing pace | Can be emotionally exhausting'),
('Lex Fridman Podcast',  '2018-01-01', 'TV14','PODCAST', 'Conversations about science, technology, history, philosophy and the nature of intelligence.', 'https://lexfridman.com/wordpress/wp-content/uploads/2020/05/lex_fridman_podcast_thumbnail.jpg', 'Fascinating diverse guests | Deep long-form format | Openminded host', 'Interviews can meander | Host delivery is very slow'),
('Huberman Lab',         '2021-01-11', 'TV14','PODCAST', 'Science and science-based tools for everyday life by Dr. Andrew Huberman.', 'https://hubermanlab.com/wp-content/uploads/2021/09/huberman-lab-podcast.jpg', 'Actionable science | High production quality | Expert insights', 'Episodes are extremely long | Ad reads break the flow');

INSERT INTO GAME (MediaID, Platform, Developer, Publisher, Genre, MinRAM, MinStorage, RecRAM, RecStorage) VALUES
(1, 'PC, PS5, Xbox Series X', 'FromSoftware', 'Bandai Namco', 'Action RPG', 12, 60, 16, 60),
(2, 'PC, PS5, Xbox Series X', 'CD Projekt Red', 'CD Projekt', 'Action RPG', 12, 70, 16, 70);

INSERT INTO MOVIE (MediaID, Director, Duration, Studio, Language) VALUES
(3, 'Denis Villeneuve', 166, 'Legendary Entertainment', 'English'),
(4, 'Christopher Nolan', 180, 'Universal Pictures', 'English');

INSERT INTO TVSHOW (MediaID, Network, Seasons, Episodes, Status, ShowRunner) VALUES
(5, 'FX / Hulu', 1, 10, 'COMPLETED', 'Rachel Kondo'),
(6, 'FX / Hulu', 3, 28, 'ONGOING',   'Christopher Storer');

INSERT INTO PODCAST (MediaID, Host, Network, Episodes, AvgDuration, Category) VALUES
(7, 'Lex Fridman',    'Independent', 430, 180, 'Technology & Science'),
(8, 'Andrew Huberman','Huberman Lab', 210, 120, 'Health & Science');

INSERT INTO EXTERNALRATING (MediaID, Source, Score, MaxScore, ReviewCount) VALUES
(1, 'Metacritic', 9.6, 10.0, 3287),
(1, 'OpenCritic', 9.5, 10.0, 180),
(2, 'Metacritic', 8.6, 10.0, 2900),
(2, 'OpenCritic', 8.7, 10.0, 210),
(3, 'Metacritic', 8.9, 10.0, 380),
(3, 'Rotten Tomatoes', 9.2, 10.0, 440),
(4, 'Metacritic', 8.8, 10.0, 310),
(4, 'Rotten Tomatoes', 9.3, 10.0, 390),
(5, 'Metacritic', 9.9, 10.0, 110),
(5, 'Rotten Tomatoes', 9.9, 10.0, 180),
(6, 'Metacritic', 9.7, 10.0, 95),
(6, 'Rotten Tomatoes', 9.8, 10.0, 160);

INSERT INTO EDITORIALREVIEW (MediaID, Reviewer, Publication, Score, Verdict, Pros, Cons, ReviewDate) VALUES
(1, 'Chris Carter',  'IGN',          10.0, 'A masterpiece that redefines open-world RPGs.',   'Breathtaking world design,Deep lore,Boss variety', 'Can feel overwhelming at first', '2022-02-24'),
(1, 'Tom Marks',     'PC Gamer',      9.6, 'FromSoftware at the absolute top of their craft.', 'Exploration rewards,Combat depth',               'Performance issues on PC',     '2022-02-24'),
(3, 'David Ehrlich', 'IndieWire',    10.0, 'Denis Villeneuve delivers a sci-fi epic for the ages.', 'Visual scale,Zendaya,Hans Zimmer score',  'Pacing in act two',            '2024-03-01'),
(5, 'Mike Hale',     'NY Times',      9.0, 'Shōgun is prestige TV at its most disciplined.',   'Production design,Acting,Historical depth',       'Slow burn may lose viewers',   '2024-02-27');
