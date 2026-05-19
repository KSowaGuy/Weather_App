CREATE DATABASE IF NOT EXISTS weatherapp;
USE weatherapp;

CREATE TABLE users (
    user_id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) NOT NULL UNIQUE,
    password_hash VARCHAR(255) NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE weather_requests (
    requests_id INT AUTO_INCREMENT PRIMARY KEY,
    user_id INT NOT NULL,
    location_query VARCHAR(100) NOT NULL,
    temperature DECIMAL(5,2),
    description VARCHAR(255),
    requested_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
);

CREATE TABLE weather_cache (
    cache_id INT AUTO_INCREMENT PRIMARY KEY,
    location_query VARCHAR(100) NOT NULL UNIQUE,
    temperature FLOAT NOT NULL,
    description VARCHAR(255) NOT NULL,
    cached_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    expires_at DATETIME NOT NULL  -- 1 hour
);
