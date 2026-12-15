USE game_library;

DROP TABLE IF EXISTS games;

CREATE TABLE games (
    id INT PRIMARY KEY,
    name VARCHAR(150) NOT NULL,
    genre VARCHAR(50),
    release_year INT,
    rating DECIMAL(3,1),
    status VARCHAR(30) DEFAULT 'Want to play'
);

INSERT INTO games (id, name, genre, release_year, rating, status) VALUES
(1, 'Arena Breakout: Infinite', 'Shooter', 2024, 7.6, 'Want to play'),
(2, 'Arknights: Endfield', 'RPG', 2026, 7.8, 'Want to play'),
(3, 'Caliber', 'Shooter', 2023, 7.0, 'Want to play'),
(4, 'Counter-Strike 2', 'Shooter', 2023, 8.2, 'Want to play'),
(5, 'Crossout Remastered', 'Action', 2017, 7.4, 'Want to play'),
(6, 'Delta Force', 'Shooter', 2024, 6.1, 'Want to play'),
(7, 'Destiny 2', 'Shooter', 2017, 8.5, 'Want to play'),
(8, 'THE FINALS', 'Shooter', 2023, 8.0, 'Want to play'),
(9, 'NTE: Neverness to Everness', 'RPG', 2026, 7.3, 'Want to play'),
(10, 'SILVA PALAE', 'Action', 2026, NULL, 'Unreleased'),
(11, 'Off The Grid', 'Shooter', 2024, 6.1, 'Want to play'),
(12, 'PUBG: BATTLEGROUNDS', 'Battle Royale', 2017, 8.6, 'Want to play'),
(13, 'Rainbow Six Siege', 'Shooter', 2015, 7.9, 'Want to play'),
(14, 'VRChat', 'Social', 2014, 7.3, 'Want to play'),
(15, 'War Robots: Frontiers', 'Action', 2022, 6.7, 'Want to play'),
(16, 'War Thunder', 'Simulation', 2013, 8.1, 'Want to play'),
(17, 'Warframe', 'Action', 2013, 6.9, 'Want to play'),
(18, 'Where Winds Meet', 'Action RPG', 2024, 7.2, 'Want to play'),
(19, 'World of Tanks', 'Action', 2010, 8.0, 'Want to play'),
(20, 'World of Tanks: HEAT', 'Action', 2026, 5.0, 'Want to play'),
(21, 'Wuthering Waves', 'RPG', 2024, 7.1, 'Want to play'),
(22, 'Zenless Zone Zero', 'Action RPG', 2024, 7.7, 'Want to play'),
(23, 'ARC Raiders', 'Shooter', 2025, 8.6, 'Want to play'),
(24, 'Dead by Daylight', 'Horror', 2016, 6.4, 'Want to play'),
(25, 'For Honor', 'Action', 2017, 7.8, 'Want to play'),
(26, 'WARDOGS', 'Shooter', 2026, 7.7, 'Want to play'),
(27, 'Cyberpunk 2077: Ultimate Edition', 'RPG', 2020, 8.5, 'Want to play'),
(28, 'Assetto Corsa', 'Racing', 2014, 7.3, 'Want to play'),
(29, 'Battlefield 6', 'Shooter', 2025, 8.3, 'Want to play'),
(30, 'Ananta', 'Action RPG', 2027, NULL, 'Unreleased');

SELECT COUNT(*) AS total_games FROM games;
SELECT * FROM games ORDER BY id;
