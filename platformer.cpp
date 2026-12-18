

#if __has_include(<SFML/Graphics.hpp>)
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <optional>
#include <random>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

static bool loadTextureIfExists(const std::string& path, sf::Texture& texture) {
    return texture.loadFromFile(path);
}

static bool loadTextureFromAnyPath(const std::vector<std::string>& candidatePaths, sf::Texture& texture) {
    for (const auto& path : candidatePaths) {
        if (loadTextureIfExists(path, texture)) {
            return true;
        }
    }
    return false;
}

class BunnyPlayer {
public:
    BunnyPlayer()
        : frames_(),
          sprite_(std::nullopt),
          currentFrame_(0),
          animationTimer_(0.f),
          frameDuration_(0.15f),
          moveSpeed_(220.f),
          moveX_(0.f),
          moveY_(0.f),
          groundY_(610.f),
          verticalVelocity_(0.f),
          gravity_(1100.f),
          jumpForce_(-575.f),
          onGround_(true),
          extraJumpsRemaining_(1) {
    }

    static sf::Texture createFallbackTexture() {
        sf::Image image(sf::Vector2u(32u, 32u), sf::Color::Magenta);
        for (unsigned int y = 0; y < 32; ++y) {
            for (unsigned int x = 0; x < 32; ++x) {
                if ((x / 8 + y / 8) % 2 == 0) {
                    image.setPixel(sf::Vector2u(x, y), sf::Color(255, 200, 50));
                }
            }
        }
        sf::Texture texture;
        if (!texture.loadFromImage(image)) {
            throw std::runtime_error("Failed to create fallback texture");
        }
        return texture;
    }

    void applyCurrentFrameAppearance() {
        if (!sprite_ || frames_.empty()) {
            return;
        }

        const float targetWidth = 110.f;
        const float targetHeight = 160.f;
        const sf::Vector2u size = frames_[currentFrame_].getSize();

        sprite_->setTexture(frames_[currentFrame_]);
        sprite_->setOrigin(sf::Vector2f(
            static_cast<float>(size.x) / 2.f,
            static_cast<float>(size.y) / 2.f
        ));
        sprite_->setScale(sf::Vector2f(
            targetWidth / static_cast<float>(size.x),
            targetHeight / static_cast<float>(size.y)
        ));
    }

    bool loadFrames() {
        const std::array<std::string, 2> framePaths = {
            "assets/Love.png",
            "assets/Love2.png",
        };

        frames_.clear();
        for (const auto& path : framePaths) {
            sf::Texture texture;
            if (!texture.loadFromFile(path)) {
                std::cerr << "Could not load image: " << path << ". Using fallback texture.\n";
                texture = createFallbackTexture();
            }
            frames_.push_back(texture);
        }

        if (frames_.empty()) {
            return false;
        }

        sprite_ = sf::Sprite(frames_.front());
        sprite_->setPosition(sf::Vector2f(120.f, groundY_));
        applyCurrentFrameAppearance();
        return true;
    }

    void update(float dt) {
        if (!sprite_) {
            return;
        }

        animationTimer_ += dt;
        if (animationTimer_ >= frameDuration_) {
            animationTimer_ -= frameDuration_;
            currentFrame_ = (currentFrame_ + 1) % frames_.size();
            applyCurrentFrameAppearance();
        }

        if (!onGround_) {
            verticalVelocity_ += gravity_ * dt;
            sprite_->move(sf::Vector2f(0.f, verticalVelocity_ * dt));

            if (sprite_->getPosition().y >= groundY_) {
                sprite_->setPosition(sf::Vector2f(sprite_->getPosition().x, groundY_));
                verticalVelocity_ = 0.f;
                onGround_ = true;
                extraJumpsRemaining_ = 1;
            }
        }
    }

    void jump() {
        if (!sprite_) {
            return;
        }

        if (onGround_) {
            verticalVelocity_ = jumpForce_;
            onGround_ = false;
            extraJumpsRemaining_ = 1;
            return;
        }

        if (extraJumpsRemaining_ > 0) {
            verticalVelocity_ = jumpForce_ * 0.88f;
            --extraJumpsRemaining_;
        }
    }

    void setGroundY(float groundY) {
        groundY_ = groundY;
        if (sprite_) {
            sprite_->setPosition(sf::Vector2f(sprite_->getPosition().x, groundY_));
        }
    }

    sf::FloatRect getBounds() const {
        if (!sprite_) {
            return sf::FloatRect();
        }

        const auto bounds = sprite_->getGlobalBounds();
        return sf::FloatRect(
            sf::Vector2f(bounds.position.x + 12.f, bounds.position.y + 18.f),
            sf::Vector2f(std::max(0.f, bounds.size.x - 24.f), std::max(0.f, bounds.size.y - 26.f))
        );
    }

    sf::Vector2f getPosition() const {
        if (!sprite_) {
            return sf::Vector2f();
        }
        return sprite_->getPosition();
    }

    void draw(sf::RenderWindow& window) const {
        if (sprite_) {
            window.draw(*sprite_);
        }
    }

private:
    std::vector<sf::Texture> frames_;
    std::optional<sf::Sprite> sprite_;
    std::size_t currentFrame_ = 0;
    float animationTimer_ = 0.f;
    float frameDuration_ = 0.15f;
    float moveSpeed_ = 220.f;
    float moveX_ = 0.f;
    float moveY_ = 0.f;
    float groundY_ = 560.f;
    float verticalVelocity_ = 0.f;
    float gravity_ = 1450.f;
    float jumpForce_ = -620.f;
    bool onGround_ = true;
    int extraJumpsRemaining_ = 1;
};

struct Coin {
    sf::Texture texture;
    sf::Sprite sprite;

    Coin(float x, float y)
        : texture(), sprite(texture) {
        const std::vector<std::string> candidatePaths = {
            "assets/reward.png",
        };

        if (!loadTextureFromAnyPath(candidatePaths, texture)) {
            sf::Image fallback(sf::Vector2u(32u, 32u), sf::Color::Transparent);
            for (unsigned int py = 0; py < 32; ++py) {
                for (unsigned int px = 0; px < 32; ++px) {
                    const float dx = static_cast<float>(px) - 15.5f;
                    const float dy = static_cast<float>(py) - 15.5f;
                    const float r = std::sqrt(dx * dx + dy * dy);
                    if (r <= 12.f) {
                        fallback.setPixel(sf::Vector2u(px, py), sf::Color(255, 215, 85));
                    }
                }
            }
            const bool loaded = texture.loadFromImage(fallback);
            (void)loaded;
            sprite.setTexture(texture);
        }

        sprite.setTexture(texture);
        sprite.setOrigin(sf::Vector2f(
            static_cast<float>(texture.getSize().x) / 2.f,
            static_cast<float>(texture.getSize().y) / 2.f
        ));
        sprite.setScale(sf::Vector2f(3.6f, 3.6f));
        sprite.setColor(sf::Color(255, 230, 100));
        sprite.setPosition(sf::Vector2f(x, y));
    }

    void update(float dt, float speed) {
        sprite.move(sf::Vector2f(-speed * dt, 0.f));
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(sprite);
    }
};

struct BonusStar {
    sf::Texture texture;
    sf::Sprite sprite;
    int bonusCoins = 5;

    BonusStar(float x, float y)
        : texture(), sprite(texture) {
        sf::Image fallback(sf::Vector2u(32u, 32u), sf::Color::Transparent);
        for (unsigned int py = 0; py < 32; ++py) {
            for (unsigned int px = 0; px < 32; ++px) {
                const float dx = static_cast<float>(px) - 15.5f;
                const float dy = static_cast<float>(py) - 15.5f;
                const float r = std::sqrt(dx * dx + dy * dy);
                if (std::abs(dx) + std::abs(dy) <= 14.f || (std::abs(dx) <= 3.f && std::abs(dy) <= 12.f) || (std::abs(dy) <= 3.f && std::abs(dx) <= 12.f)) {
                    fallback.setPixel(sf::Vector2u(px, py), sf::Color(124, 210, 255));
                }
            }
        }
        if (!texture.loadFromImage(fallback)) {
            std::cerr << "Failed to create fallback texture for obstacle.\n";
        }

        sprite.setTexture(texture);
        sprite.setOrigin(sf::Vector2f(
            static_cast<float>(texture.getSize().x) / 2.f,
            static_cast<float>(texture.getSize().y) / 2.f
        ));
        sprite.setScale(sf::Vector2f(1.9f, 1.9f));
        sprite.setPosition(sf::Vector2f(x, y));
    }

    void update(float dt, float speed) {
        sprite.move(sf::Vector2f(-speed * dt, 0.f));
    }

    sf::FloatRect getBounds() const {
        const auto bounds = sprite.getGlobalBounds();
        return sf::FloatRect(
            sf::Vector2f(bounds.position.x + 5.f, bounds.position.y + 4.f),
            sf::Vector2f(std::max(0.f, bounds.size.x - 10.f), std::max(0.f, bounds.size.y - 8.f))
        );
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(sprite);
    }
};

struct Obstacle {
    sf::RectangleShape body;
    sf::Texture texture;
    sf::Sprite sprite;
    bool useSprite = false;

    Obstacle(float x, float y, float w, float h, sf::Color color)
        : body(sf::Vector2f(w, h)), texture(), sprite(texture) {
        body.setPosition(sf::Vector2f(x, y));
        body.setFillColor(color);
        body.setOutlineColor(sf::Color(90, 110, 160));
        body.setOutlineThickness(3.f);

        const std::vector<std::string> candidatePaths = {
            "assets/obstacle.png",
            "assets/obstacle1.png",
            "assets/obstacle2.png"
        };

        for (const auto& path : candidatePaths) {
            if (texture.loadFromFile(path)) {
                sprite.setTexture(texture);
                sprite.setPosition(sf::Vector2f(x, y));
                sprite.setScale(sf::Vector2f(w / 120.f, h / 120.f));
                useSprite = true;
                break;
            }
        }
    }

    void update(float dt, float speed) {
        body.move(sf::Vector2f(-speed * dt, 0.f));
        if (useSprite) {
            sprite.move(sf::Vector2f(-speed * dt, 0.f));
        }
    }

    sf::FloatRect getBounds() const {
        return body.getGlobalBounds();
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(body);
        if (useSprite) {
            window.draw(sprite);
        }
    }
};

int main() {
    sf::RenderWindow window(sf::VideoMode({1200u, 700u}), "Offline Bunny Runner");
    window.setFramerateLimit(60);

    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("assets/kawaii.png")) {
        std::cerr << "Could not load background image: assets/kawaii.png\n";
    }

    backgroundTexture.setRepeated(true);
    sf::Sprite backgroundSprite(backgroundTexture);
    const float backgroundScale = 1.18f;
    backgroundSprite.setScale(sf::Vector2f(backgroundScale, backgroundScale));
    backgroundSprite.setPosition(sf::Vector2f(0.f, -40.f));

    float backgroundOffset = 0.f;

    BunnyPlayer player;
    if (!player.loadFrames()) {
        std::cerr << "Could not load player frames.\n";
        return 1;
    }

    const float groundY = 610.f;
    player.setGroundY(groundY);
    std::vector<float> rewards;
    rewards.push_back(100.f);


    std::vector<Obstacle> obstacles;
    std::vector<Coin> coins;
    std::vector<BonusStar> bonusStars;
    float spawnTimer = 4.0f;
    float coinSpawnTimer = 3.2f;
    float starSpawnTimer = 7.5f;
    float obstacleSpeed = 250.f;
    float score = 0.f;
    int coinCount = 0;
    bool gameOver = false;
    bool bonusSpawnsUnlocked = false;
    bool coinTrailSpawned = false;

    auto resetGame = [&]() {
        obstacles.clear();
        coins.clear();
        bonusStars.clear();
        spawnTimer = 1.2f;
        coinSpawnTimer = 2.4f;
        starSpawnTimer = 6.0f;
        obstacleSpeed = 360.f;
        score = 0.f;
        coinCount = 0;
        gameOver = false;
        bonusSpawnsUnlocked = false;
        coinTrailSpawned = false;
        player.setGroundY(groundY);
        player.jump();
        player.update(0.f);
        backgroundOffset = 0.f;
    };

    sf::Font font;
    if (!font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
        std::cerr << "Could not load font.\n";
    }

    sf::Text scoreText(font, "Score: 0", 28U);
    scoreText.setFillColor(sf::Color::Blue);
    scoreText.setPosition(sf::Vector2f(20.f, 20.f));

    sf::Text coinText(font, "Coins: 0", 28U);
    coinText.setFillColor(sf::Color(255, 200, 80));
    coinText.setPosition(sf::Vector2f(200.f, 20.f));

    sf::RectangleShape ground(sf::Vector2f(1200.f, 32.f));
    ground.setPosition(sf::Vector2f(0.f, 645.f));
    ground.setFillColor(sf::Color(167, 123, 107, 220));
    ground.setOutlineColor(sf::Color(110, 80, 69, 180));
    ground.setOutlineThickness(1.5f);

    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (event->is<sf::Event::KeyPressed>()) {
                const auto key = event->getIf<sf::Event::KeyPressed>();
                if (key && key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                }
                if (key && key->code == sf::Keyboard::Key::R) {
                    resetGame();
                }
                if (key && (key->code == sf::Keyboard::Key::W || key->code == sf::Keyboard::Key::LShift || key->code == sf::Keyboard::Key::RShift)) {
                    if (!gameOver) {
                        player.jump();
                    }
                }
            }
        }

        if (!gameOver) {
            const float dt = clock.restart().asSeconds();
            score += dt * 12.f;
            spawnTimer -= dt;
            coinSpawnTimer -= dt;
            starSpawnTimer -= dt;
            if (score < 12.f) {
                obstacleSpeed += dt * 0.8f;
            } else {
                obstacleSpeed += dt * 1.8f;
            }

            if (spawnTimer <= 0.f) {
                const float width = 60.f;
                const float height = 60.f;
                const float groundTop = 610.f;
                const float obstacleY = groundTop - 62.f;

                obstacles.emplace_back(980.f, obstacleY, width, height, sf::Color(160, 223, 255));

                if (score < 12.f) {
                    spawnTimer = 3.8f + static_cast<float>(rand() % 90) / 25.f;
                } else {
                    spawnTimer = std::max(1.6f, 2.6f - score * 0.006f);
                }
            }

            if (!coinTrailSpawned) {
                coinTrailSpawned = true;
                const float startX = std::max(250.f, player.getPosition().x + 220.f);
                const float baseY = groundY - 130.f;

                for (int i = 0; i < 7; ++i) {
                    const float x = startX + i * 42.f;
                    const float y = baseY + std::sin(static_cast<float>(i) * 0.9f) * 24.f;
                    coins.emplace_back(x, y);
                }
            }

            if (!bonusSpawnsUnlocked && (score >= 75.f )) {
                bonusSpawnsUnlocked = true;
                const float coinX = 1200.f + 30.f;
                const float lowCoinY = groundY - 90.f;
                const float highCoinY = groundY - 170.f;
                coins.emplace_back(coinX, lowCoinY);
                coins.emplace_back(coinX + 70.f, highCoinY);

                const float starX = 1200.f + 130.f;
                const float lowStarY = groundY - 150.f;
                const float highStarY = groundY - 230.f;
                bonusStars.emplace_back(starX, lowStarY);
                bonusStars.emplace_back(starX + 80.f, highStarY);

                coinSpawnTimer = 1.8f + static_cast<float>(rand() % 100) / 55.f;
                starSpawnTimer = 6.5f + static_cast<float>(rand() % 100) / 30.f;
            }

            if (bonusSpawnsUnlocked && coinSpawnTimer <= 0.f) {
                const float coinX = 1200.f + 30.f;
                const float lowCoinY = groundY - 90.f;
                const float highCoinY = groundY - 170.f;
                const float coinY = (rand() % 2 == 0) ? lowCoinY : highCoinY;
                coins.emplace_back(coinX, coinY);
                coinSpawnTimer = 1.8f + static_cast<float>(rand() % 100) / 55.f;
            }

            if (bonusSpawnsUnlocked && starSpawnTimer <= 0.f) {
                const float starX = 1200.f + 30.f;
                const float lowStarY = groundY - 150.f;
                const float highStarY = groundY - 230.f;
                const float starY = (rand() % 2 == 0) ? lowStarY : highStarY;
                bonusStars.emplace_back(starX, starY);
                starSpawnTimer = 6.5f + static_cast<float>(rand() % 100) / 30.f;
            }

            for (auto& obstacle : obstacles) {
                obstacle.update(dt, obstacleSpeed);
            }

            for (auto& coin : coins) {
                coin.update(dt, obstacleSpeed);
            }

            for (auto& star : bonusStars) {
                star.update(dt, obstacleSpeed);
            }

            for (auto it = obstacles.begin(); it != obstacles.end();) {
                if (it->sprite.getPosition().x + it->sprite.getGlobalBounds().size.x < 0.f) {
                    it = obstacles.erase(it);
                } else {
                    ++it;
                }
            }

            for (auto it = coins.begin(); it != coins.end();) {
                if (it->sprite.getPosition().x + it->sprite.getGlobalBounds().size.x < 0.f) {
                    it = coins.erase(it);
                } else {
                    ++it;
                }
            }

            for (auto it = bonusStars.begin(); it != bonusStars.end();) {
                if (it->sprite.getPosition().x + it->sprite.getGlobalBounds().size.x < 0.f) {
                    it = bonusStars.erase(it);
                } else {
                    ++it;
                }
            }

            player.update(dt);

            for (auto it = coins.begin(); it != coins.end();) {
                if (player.getBounds().findIntersection(it->getBounds()).has_value()) {
                    it = coins.erase(it);
                    coinCount += 1;
                    score += 10.f;
                } else {
                    ++it;
                }
            }

            for (auto it = bonusStars.begin(); it != bonusStars.end();) {
                if (player.getBounds().findIntersection(it->getBounds()).has_value()) {
                    it = bonusStars.erase(it);
                    coinCount += it->bonusCoins;
                    score += 25.f;
                } else {
                    ++it;
                }
            }

            for (const auto& obstacle : obstacles) {
                if (player.getBounds().findIntersection(obstacle.getBounds()).has_value()) {
                    gameOver = true;
                    break;
                }
            }
        }

        const float dt = clock.restart().asSeconds();
        backgroundOffset -= 20.f * dt;
        if (backgroundOffset <= -backgroundTexture.getSize().x * backgroundSprite.getScale().x) {
            backgroundOffset = 0.f;
        }

        window.clear(sf::Color(245, 245, 245));

        backgroundSprite.setPosition(sf::Vector2f(backgroundOffset, 0.f));
        window.draw(backgroundSprite);

        ground.setPosition(sf::Vector2f(0.f, 645.f));
        window.draw(ground);

        for (const auto& coin : coins) {
            coin.draw(window);
        }

        for (const auto& star : bonusStars) {
            star.draw(window);
        }

        for (const auto& obstacle : obstacles) {
            obstacle.draw(window);
        }

        player.draw(window);

        scoreText.setString("Score: " + std::to_string(static_cast<int>(score)));
        coinText.setString("Coins: " + std::to_string(coinCount));
        window.draw(scoreText);
        window.draw(coinText);

        if (gameOver) {
            sf::Text gameOverText(font, "Game Over", 48U);
            gameOverText.setFillColor(sf::Color(255, 150, 180));
            gameOverText.setPosition(sf::Vector2f(470.f, 220.f));
            window.draw(gameOverText);
        }

        window.display();
    }

    return 0;
}



#else
#include <iostream>

int main() {
    std::cerr << "SFML headers were not found. Install SFML and make sure its include directory is available to the compiler.\n";
    return 1;
}
#endif