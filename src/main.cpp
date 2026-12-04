#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <string>
#include "Player.h"
#include "Portal.h"
#include "Button.h"
#include "Level.h"

sf::RectangleShape setupPlatform( float xSize, float ySize, float xPosition, float yPosition, sf::Texture& groundTexture)
{
	sf::RectangleShape platform;
	platform.setSize({ xSize, ySize });
	platform.setFillColor(sf::Color::White);
	platform.setPosition({ xPosition, yPosition });

	platform.setTexture(&groundTexture);
	groundTexture.setRepeated(true);
	platform.setTextureRect(sf::IntRect({ 0, 0 }, { static_cast<int>(xSize), static_cast<int>(ySize) }));

	return platform;
}

sf::CircleShape setupTriangle(float radius, int points, float xPosition, float yPosition, float rotation, sf::Texture& triangleTexture)
{
	sf::CircleShape triangle;
	triangle.setRadius(radius);
	triangle.setPointCount(points);
	triangle.setPosition({ xPosition, yPosition });
	triangle.setRotation(sf::degrees(rotation));

	triangle.setTexture(&triangleTexture);
	triangleTexture.setRepeated(true);
	triangle.setTexture(&triangleTexture);

	return triangle;
}


sf::Text deathCounter(int deathCounter, sf::Font& font)
{
	sf::Text totalDeaths(font);
	totalDeaths.setString("Deaths: " + std::to_string(deathCounter));
	totalDeaths.setCharacterSize(30);
	totalDeaths.setPosition(sf::Vector2(0.f, 400.f));

	return totalDeaths;
}


enum class GameState
{
	MainMenu,
	PauseMenu,
	LevelSelection,
	Level1,
	Level2,
	LevelComplete,
	Quit
};

void updateCamera(Player& player, sf::View& camera, sf::RenderWindow& window)
{
	camera.setCenter(player.getPosition());
	window.setView(camera);
}

void drawGame(sf::RenderWindow& window,
	std::vector<Portal>& portals,
	std::vector<sf::RectangleShape>& platforms,
	std::vector<sf::CircleShape>& triangles,
	sf::Text& deaths)
{
	for (auto& portal : portals)
	{
		portal.draw(window);
	}

	for (auto& platform : platforms)
	{
		window.draw(platform);
	}

	for (auto& triangle : triangles)
	{
		window.draw(triangle);
	}

	window.draw(deaths);
}

GameState mainMenu(sf::RenderWindow& window, sf::Font& font, Player& player, sf::View& camera, sf::Clock& clock, bool& mouseClicked)
{
	static sf::SoundBuffer buffer;
	static bool soundLoaded = buffer.loadFromFile("click.mp3");
	static sf::Sound clickSound(buffer);

	Button playButton({ 350.f, 200.f }, { 100.f, 50.f }, sf::Color::Red, font, "Play");
	playButton.buttonHoverHighlight(window);
	playButton.draw(window);

	Button quitButton({ 350.f, 275.f }, { 100.f, 50.f }, sf::Color::Red, font, "Quit");
	quitButton.buttonHoverHighlight(window);
	quitButton.draw(window);

	if(playButton.buttonClick(window, mouseClicked))
	{
		if (soundLoaded) clickSound.play();
		player.reset();
		camera.setCenter(player.getPosition());
		clock.restart();
		return GameState::LevelSelection;
	}
	else if (quitButton.buttonClick(window, mouseClicked))
	{
		if (soundLoaded)
		{
			clickSound.play();
			while (clickSound.getStatus() == sf::Sound::Status::Playing)
			{
				sf::sleep(sf::milliseconds(1));
			}
		}
		return GameState::Quit;
	}

	return GameState::MainMenu;
}

GameState pauseMenu(sf::RenderWindow& window, sf::Font& font, Player& player, sf::View& camera, sf::Clock& clock, bool& mouseClicked)
{
	static sf::SoundBuffer buffer;
	static bool soundLoaded = buffer.loadFromFile("click.mp3");
	static sf::Sound clickSound(buffer);


	Button mainMenuButton({ 350.f, 275.f }, { 100.f, 50.f }, sf::Color::Red, font, "Main Menu");
	mainMenuButton.buttonHoverHighlight(window);
	mainMenuButton.draw(window);

	if (mainMenuButton.buttonClick(window, mouseClicked))
	{
		if (soundLoaded) clickSound.play();
		player.reset();
		camera.setCenter(player.getPosition());
		clock.restart();

		return GameState::MainMenu;
	}

	return GameState::PauseMenu;
}

GameState levelSelection(sf::RenderWindow& window, sf::Font& font, Player& player, sf::View& camera, sf::Clock& clock, bool& mouseClicked)
{
	static sf::SoundBuffer buffer;
	static bool soundLoaded = buffer.loadFromFile("click.mp3");
	static sf::Sound clickSound(buffer);

	Button level1Button({ 350.f, 200.f }, { 100.f, 50.f }, sf::Color::Red, font, "Level 1");
	level1Button.buttonHoverHighlight(window);
	level1Button.draw(window);

	Button level2Button({ 350.f, 275.f }, { 100.f, 50.f }, sf::Color::Red, font, "Level 2");
	level2Button.buttonHoverHighlight(window);
	level2Button.draw(window);

	if (level1Button.buttonClick(window, mouseClicked))
	{
		if (soundLoaded) clickSound.play();
		player.reset();
		camera.setCenter(player.getPosition());
		clock.restart();
		return GameState::Level1;
	}
	else if(level2Button.buttonClick(window, mouseClicked))
	{
		if (soundLoaded) clickSound.play();
		player.reset();
		camera.setCenter(player.getPosition());
		clock.restart();
		return GameState::Level2;
	}

	return GameState::LevelSelection;
}

GameState winScreen(sf::RenderWindow& window, sf::Text& winText, sf::Font& font, Player& player, sf::View& camera, sf::Clock& clock, bool& mouseClicked, GameState& currentLevel)
{
	static sf::SoundBuffer buffer;
	static bool soundLoaded = buffer.loadFromFile("click.mp3");
	static sf::Sound clickSound(buffer);

	sf::Text text(font);

	window.clear(sf::Color::Black);
	window.setView(window.getDefaultView());

	winText.setString("You win");
	winText.setCharacterSize(30);
	winText.setPosition(sf::Vector2(350.f, 250.f));

	Button replayButton({ 350.f, 200.f }, { 100.f, 50.f }, sf::Color::Red, font, "Replay");
	replayButton.buttonHoverHighlight(window);
	replayButton.draw(window);

	Button mainMenuButton({ 350.f, 275.f }, { 100.f, 50.f }, sf::Color::Red, font, "Main Menu");
	mainMenuButton.buttonHoverHighlight(window);
	mainMenuButton.draw(window);

	Button quitButton({ 350.f, 350.f }, { 100.f, 50.f }, sf::Color::Red, font, "Quit");
	quitButton.buttonHoverHighlight(window);
	quitButton.draw(window);

	if (replayButton.buttonClick(window, mouseClicked))
	{
		if (soundLoaded) clickSound.play();
		player.reset();
		camera.setCenter(player.getPosition());
		clock.restart();
		return currentLevel;
	}
	else if (mainMenuButton.buttonClick(window, mouseClicked))
	{
		if (soundLoaded) clickSound.play();
		return GameState::MainMenu;
	}
	else if (quitButton.buttonClick(window, mouseClicked))
	{
		if (soundLoaded)
		{
			clickSound.play();
			while (clickSound.getStatus() == sf::Sound::Status::Playing)
			{
				sf::sleep(sf::milliseconds(1));
			}
		}
		return GameState::Quit;
	}

	return GameState::LevelComplete;
}

Level createLevel1(sf::Texture& groundTexture, sf::Texture& obstacleTexture, sf::Texture& portalTexture)
{
	Level level(4000.f);

	// Starting platform
	level.addPlatform(800.f, 30.f, 0.f, 570.f, groundTexture);

	// Staircase
	level.addPlatform(50.f, 30.f, 950.f, 500.f, groundTexture);
	level.addPlatform(50.f, 30.f, 1150.f, 430.f, groundTexture);
	level.addPlatform(50.f, 30.f, 1350.f, 360.f, groundTexture);

	// Ceiling for the gravity-reversed section
	level.addPlatform(1050.f, 30.f, 1550.f, 0.f, groundTexture);

	// Floor beneath the gravity-reversed section
	level.addPlatform(800.f, 30.f, 1800.f, 570.f, groundTexture);

	// Final stretch
	level.addPlatform(1400.f, 30.f, 2600.f, 570.f, groundTexture);

	// Introductory obstacles
	level.addTriangle(20.f, 3, 400.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 430.f, 540.f, 0.f, obstacleTexture);

	// Ceiling obstacles
	level.addTriangle(20.f, 3, 2100.f, 60.f, 180.f, obstacleTexture);
	level.addTriangle(20.f, 3, 2150.f, 60.f, 180.f, obstacleTexture);
	level.addTriangle(20.f, 3, 2200.f, 60.f, 180.f, obstacleTexture);

	// Final obstacles
	level.addTriangle(20.f, 3, 3100.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 3130.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 3160.f, 540.f, 0.f, obstacleTexture);

	level.addTriangle(20.f, 3, 3550.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 3580.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 3610.f, 540.f, 0.f, obstacleTexture);

	// Portals
	level.addPortal(1650.f, 175.f, 2.f, 2.f, portalTexture);
	level.addPortal(2450.f, 30.f, 2.f, 2.f, portalTexture);


	return level;
}

Level createLevel2(sf::Texture& groundTexture,
	sf::Texture& obstacleTexture,
	sf::Texture& portalTexture)
{
	Level level(4800.f);

	// Ceiling for the whole level
	level.addPlatform(4800.f, 30.f, 0.f, 300.f, groundTexture);

	// Zone 1 floor
	level.addPlatform(1650.f, 30.f, 0.f, 570.f, groundTexture);

	// Zone 2 floor
	level.addPlatform(550.f, 30.f, 1850.f, 570.f, groundTexture);

	// Zone 3 floor
	level.addPlatform(1500.f, 30.f, 3300.f, 570.f, groundTexture);

	// Zone 1 obstacles
	level.addTriangle(20.f, 3, 400.f, 540.f, 0.f, obstacleTexture);

	level.addTriangle(20.f, 3, 800.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 830.f, 540.f, 0.f, obstacleTexture);

	level.addTriangle(20.f, 3, 1200.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 1230.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 1260.f, 540.f, 0.f, obstacleTexture);

	// Zone 2 ceiling obstacles
	level.addTriangle(20.f, 3, 2700.f, 360.f, 180.f, obstacleTexture);
	level.addTriangle(20.f, 3, 2730.f, 360.f, 180.f, obstacleTexture);
	level.addTriangle(20.f, 3, 2760.f, 360.f, 180.f, obstacleTexture);

	level.addTriangle(20.f, 3, 3100.f, 360.f, 180.f, obstacleTexture);
	level.addTriangle(20.f, 3, 3130.f, 360.f, 180.f, obstacleTexture);

	// Zone 3 floor obstacles
	level.addTriangle(20.f, 3, 3950.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 3980.f, 540.f, 0.f, obstacleTexture);
	level.addTriangle(20.f, 3, 4010.f, 540.f, 0.f, obstacleTexture);

	level.addTriangle(20.f, 3, 4400.f, 540.f, 0.f, obstacleTexture);

	// Reverse gravity
	level.addPortal(2250.f, 442.f, 2.f, 2.f, portalTexture);

	// Restore gravity
	level.addPortal(3500.f, 330.f, 2.f, 2.f, portalTexture);

	return level;
}

int main()
{
	GameState gameState = GameState::MainMenu;
	GameState currentLevel;
	sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "My Window");
	
	sf::Texture groundTexture;
	if (!groundTexture.loadFromFile("ground.jpg")) return 1;

	sf::Texture obstacleTexture;
	if (!obstacleTexture.loadFromFile("obstacle.jpg")) return 1;

	sf::Texture portalTexture;
	if (!portalTexture.loadFromFile("portal.png")) return 1;

	sf::SoundBuffer buffer;
	if(!buffer.loadFromFile("portalWoosh.mp3")) return 1;
	sf::Sound portalSound(buffer);

	Player player;
	if (!player.loadTextures())
		return 1;

	sf::View camera(sf::Vector2f(0.f, 0.f), sf::Vector2f(800.f, 600.f));

	Level level1 = createLevel1(groundTexture, obstacleTexture, portalTexture);
	Level level2 = createLevel2(groundTexture, obstacleTexture, portalTexture);

	sf::Font font;
	if (!font.openFromFile("text.ttf")) { return 1; }

	sf::Clock clock;

	sf::Text deaths = deathCounter(player.getTotalDeaths(), font);

	sf::Text winText(font);

	bool mouseClicked = false;


	while (window.isOpen())
	{
		mouseClicked = false;

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				window.close();

			if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
			{
				if (keyPressed->code == sf::Keyboard::Key::Escape)
				{
					gameState = GameState::PauseMenu;
				}
			}

			if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>())
			{
				if (mouseButton->button == sf::Mouse::Button::Left)
				{
					mouseClicked = true;
				}
			}
		}


		if (gameState == GameState::MainMenu)
		{
			window.clear(sf::Color::Black);
			window.setView(window.getDefaultView());
			gameState = mainMenu(window, font, player, camera, clock, mouseClicked);
		}
		else if (gameState == GameState::PauseMenu)
		{
			window.clear(sf::Color::Black);
			window.setView(window.getDefaultView());
			gameState = pauseMenu(window, font, player, camera, clock, mouseClicked);
		}
		else if (gameState == GameState::LevelSelection)
		{
			window.clear(sf::Color::Black);
			window.setView(window.getDefaultView());
			gameState = levelSelection(window, font, player, camera, clock, mouseClicked);
		}
		else if (gameState == GameState::Level1)
		{
			currentLevel = GameState::Level1;

			float deltaTime = clock.restart().asSeconds();

			if (level1.isComplete(player))
			{
				gameState = GameState::LevelComplete;
			}

			level1.update(player, deltaTime, portalSound);

			updateCamera(player, camera, window);

			deaths.setString(
				"Deaths: " + std::to_string(player.getTotalDeaths())
			);

			window.clear();

			level1.draw(window);
			window.draw(deaths);
			player.draw(window);

		}
		else if (gameState == GameState::Level2)
		{
			currentLevel = GameState::Level2;

			float deltaTime = clock.restart().asSeconds();

			if (level2.isComplete(player))
			{
				gameState = GameState::LevelComplete;
			}

			level2.update(player, deltaTime, portalSound);

			updateCamera(player, camera, window);

			deaths.setString(
				"Deaths: " + std::to_string(player.getTotalDeaths())
			);

			window.clear();

			level2.draw(window);
			window.draw(deaths);
			player.draw(window);
		}
		else if (gameState == GameState::LevelComplete)
		{
			gameState = winScreen(window, winText, font, player, camera, clock, mouseClicked, currentLevel);
		}
		else if (gameState == GameState::Quit)
		{
			return 0;
		}

		window.display();
	}
}
